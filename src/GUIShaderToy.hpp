#pragma once 

#include "GLWidget.hpp"
#include "ImGuiFileDialog/ImGuiFileDialog.h"
#include <string>

class GUIShaderToy {
    
public:
    GUIShaderToy();
    ~GUIShaderToy();

    // ImGui setup i cleanup
    void setup_imgui(GLFWwindow* window);
    void cleanup_imgui();

    // Render ImGui
    void render_imgui(GLWidget& glWidget);

    // Configuració de la GUI
    void    setConfig(GPUSetup& config) { setup = &config; }
    GPUSetup *getConfig() { return setup; }

private:

    bool fileObj = false;
    bool fileTexture = false;
    bool fileScene = false;
    GPUSetup *setup;
    std::string selectedShading;
    std::string envMap;

    // Components de la GUI
    void renderMenus(GLWidget& glWidget);
    void renderControls(GLWidget& glWidget);

    void openFileDialog(const char *extension, const char *title = "Select a File", const char *initialPath = "./");
    void handleFileDialogResult(GLWidget& glWidget);

    bool renderColorPicker(const char* label, glm::vec3* color);

    static std::string makeCaptureFilename();
   
};
