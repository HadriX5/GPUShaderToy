
#include <iostream>
#include "GUIShaderToy.hpp"
#include "GLWidget.hpp"
#include "Utilities/ProgramArgs.hpp"
#include "Utilities/TestUtils.hpp"

#define GL_SILENCE_DEPRECATION

// Inicialitzacions de GL
bool initializeGLFW();
bool initializeGLEW();
GLFWwindow* createWindow(int width, int height, const char* title);

// Funcions de renderització
void startImGuiFrame();
void refreshGUI();

// Funcions de neteja
void cleanup(GLFWwindow* window, GUIShaderToy& gui);

// Callbacks d'events
void setupCallbacks(GLFWwindow* window);
void glfw_error_callback(int error, const char* description);
void mouse_button_callback(GLFWwindow* window, int button, int action, int mods);
void cursor_position_callback(GLFWwindow* window, double xpos, double ypos);

GLWidget *glWidgetPtr = nullptr;


int main(int argc, char *argv[])
{
    ProgramArgs args;
    if (!ProgramArgs::parse(argc, argv, args, std::cerr)) {
        ProgramArgs::printHelp(argc > 0 ? argv[0] : "P2-GPUShaderToy", std::cerr);
        return 2;
    }
    if (args.showHelp) {
        ProgramArgs::printHelp(argc > 0 ? argv[0] : "P2-GPUShaderToy", std::cout);
        return 0;
    }

    // Initialize GLFW and create window
    if (!initializeGLFW())
        return -1;
    
    // Create window with graphics context
    GLFWwindow* window = createWindow(1600, 1200, "GPU-ZBuffer GPU - 2025-26");
    if (window == NULL)
        return -1;
    
    // Initialize GLEW
    if (!initializeGLEW())
        return -1;

    int display_w, display_h; 
    glfwGetFramebufferSize(window, &display_w, &display_h);
    // Setup GUI system
    GUIShaderToy gui;
    GPUSetup config(display_w, display_h);
    gui.setConfig(config);
    gui.setup_imgui(window);

    // Inicialització del widget OpenGL segons les dimensions de la finestra

    GLWidget glWidget(display_w, display_h);
    glWidgetPtr = &glWidget;
    glWidget.initializeGL();

    if (!args.startupSceneFile.empty()) {
        glWidget.loadScene(args.startupSceneFile.c_str());
    }

    if (!args.outFile.empty()) {
        glWidget.requestExport(args.outFile.c_str(), args.withGUI);
    }
    const bool closeAfterCliExport = !args.outFile.empty();

    // Set up callbacks
    setupCallbacks(window);
    int exitCode = 0;
    
    // Main rendering loop
    while (!glfwWindowShouldClose(window)) {
        glfwPollEvents();
        
        startImGuiFrame();
        
        int display_w, display_h;
        glfwGetFramebufferSize(window, &display_w, &display_h);

        if (args.compareMode() || !args.outFile.empty()) {
            // Mode test: viewport ocupa tota la finestra, sense GUI
            glViewport(0, 0, display_w, display_h);
        } else {
            // Mode normal: amb GUI
            float current_vp_width = display_w/4;
            float current_vp_height = display_h/2;
            ImGui::SetNextWindowPos({0, 10});
            ImGui::SetNextWindowSize({current_vp_width, current_vp_height}); 
            gui.render_imgui(glWidget);
        }
        
        glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);
        glWidget.paintGL();

        const bool exportWithoutGUI = glWidget.hasPendingExport() && !glWidget.getPendingExportWithGUI();
        if (args.compareMode()) {
            Image rendered = TestUtils::captureCurrentRender();
            exitCode = TestUtils::processRenderedImage(rendered, args, std::cout, std::cerr);
            if (glWidget.hasPendingExport()) {
                glWidget.clearPendingExport();
            }
            glfwSetWindowShouldClose(window, GLFW_TRUE);
        } else if (exportWithoutGUI) {
            glWidget.saveCurrentRender(glWidget.getPendingExportFile().c_str(), false);
            glWidget.clearPendingExport();
            if (closeAfterCliExport) {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }
        }

        ImGui::End();
        refreshGUI();

        if (!args.compareMode() && glWidget.hasPendingExport() && glWidget.getPendingExportWithGUI()) {
            glWidget.saveCurrentRender(glWidget.getPendingExportFile().c_str(), true);
            glWidget.clearPendingExport();
            if (closeAfterCliExport) {
                glfwSetWindowShouldClose(window, GLFW_TRUE);
            }
        }
    
        glfwSwapBuffers(window);
    }

    // Clean up
    cleanup(window, gui);

    return exitCode;
}

// Initialize GLFW with error callback
bool initializeGLFW() {
    glfwSetErrorCallback(glfw_error_callback);
#ifdef __linux__
    //glfwInitHint(GLFW_PLATFORM, GLFW_PLATFORM_X11);
#endif
    if (!glfwInit()) {
        std::cerr << "Failed to initialize GLFW\n";
        return false;
    }
    return true;
}

// Create and configure window
GLFWwindow* createWindow(int width, int height, const char* title) {
    // Configure OpenGL 3.3 Core Profile
    glfwWindowHint(GLFW_CONTEXT_VERSION_MAJOR, 3);
    glfwWindowHint(GLFW_CONTEXT_VERSION_MINOR, 3);
    glfwWindowHint(GLFW_OPENGL_PROFILE, GLFW_OPENGL_CORE_PROFILE);
    glfwWindowHint(GLFW_RESIZABLE, GLFW_FALSE);
#ifdef __APPLE__
    glfwWindowHint(GLFW_OPENGL_FORWARD_COMPAT, GL_TRUE);
#endif

    // Create window
    GLFWwindow* window = glfwCreateWindow(width, height, title, NULL, NULL);
    if (window == NULL) {
        std::cerr << "Failed to create GLFW window\n";
        glfwTerminate();
        return NULL;
    }
    
    glfwMakeContextCurrent(window);

    int fb_w, fb_h;
    glfwGetFramebufferSize(window, &fb_w, &fb_h);
    if (fb_w != width || fb_h != height) {
        std::cerr << "Advertència: framebuffer (" << fb_w << "x" << fb_h 
                  << ") diferent de la mida demanada (" << width << "x" << height << ")\n";
    }

    glfwSwapInterval(1); // Enable vsync
    
    return window;
}

// Initialize GLEW
bool initializeGLEW() {
    if (glewInit() != GLEW_OK) {
        std::cerr << "Failed to initialize GLEW\n";
        return false;
    }
    return true;
}

// Set up necessary callbacks
void setupCallbacks(GLFWwindow* window) {
    glEnable(GL_DEPTH_TEST);
    glfwSetMouseButtonCallback(window, mouse_button_callback);
    glfwSetCursorPosCallback(window, cursor_position_callback);
}

// Start a new ImGui frame
void startImGuiFrame() {
    ImGui_ImplOpenGL3_NewFrame();
    ImGui_ImplGlfw_NewFrame();
    ImGui::NewFrame();
}

// Render ImGui
void refreshGUI() {
    ImGui::Render();
    ImGui_ImplOpenGL3_RenderDrawData(ImGui::GetDrawData());
}

// Clean up resources
void cleanup(GLFWwindow* window, GUIShaderToy& gui) {
    gui.cleanup_imgui();
    glfwDestroyWindow(window);
    glfwTerminate();
}



// Callbacks

void glfw_error_callback(int error, const char* description)
{
    std::cerr << "Glfw Error " << error << ": " << description << std::endl;
}

void mouse_button_callback(GLFWwindow* window, int button, int action, int mods)
{
    // Passa l'esdeveniment a ImGui
    ImGui_ImplGlfw_MouseButtonCallback(window, button, action, mods);

    // Comprova si algun widget d'ImGui necessita capturar l'entrada del ratolí
    if (ImGui::GetIO().WantCaptureMouse)
        return;  // No processar l'esdeveniment per a la finestra OpenGL

    if (glWidgetPtr) {
        glWidgetPtr->mousePressEvent(window, button, action, mods);
    }
}

void cursor_position_callback(GLFWwindow* window, double xpos, double ypos)
{
    // Forward de l'event a ImGui
    ImGui_ImplGlfw_CursorPosCallback(window, xpos, ypos);

    // Si ImGui necessita capturar el ratolí, no processem més
    if (ImGui::GetIO().WantCaptureMouse)
        return;

    if (glWidgetPtr) {
        glWidgetPtr->mouseMoveEvent(window, xpos, ypos);
    }
}


    