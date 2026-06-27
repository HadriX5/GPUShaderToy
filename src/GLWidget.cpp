#include "GLWidget.hpp"
#include "Resources/DataService.hpp"
#include "Scene/GPUMaterial/GPUMaterialFactory.hpp"
#include "Scene/GPUShaders/GPUShaderFactory.hpp"
#include "Utilities/Image.hpp"
#include <cstdio>

GLWidget::GLWidget(int w, int h) : scene(nullptr), camera(nullptr), lightsManager(nullptr), xRot(0.0f), yRot(0.0f), zRot(0.0f),
 shader(0), mousePressed(false), lastMouseX(0.0), lastMouseY(0.0)
{
    // inicialització de la configuració
    setup = GPUSetup(w, h); 
    transform = glm::mat4(1.0f);
}

GLWidget::~GLWidget()
{
}


void GLWidget::initializeGL()
{
    // inicialitzacions OpenGL
    setupOpenGLFeatures();
    
    // Inicialitzacions dels shaders
    std::cout << "Inicialització dels shaders\n";
    initShadersGPU();

    // Creació dels objectes de l'escena
    std::cout << "Inicialització del mon virtual\n";
    initScene();  

    // Activació del shader per defecte i enviament del mon a la GPU
    activateShader("Color", NULL);
}

// Activa les característiques d'OpenGL que es faran servir
void GLWidget::setupOpenGLFeatures()
{
    glEnable(GL_DEPTH_TEST);
    glEnable(GL_CULL_FACE);
    glEnable(GL_RGBA);
    glEnable(GL_DOUBLE);
}

// Inicialització de la geometria de l'escena i preparació per enviar-la a la GPU
void GLWidget::initScene()
{
    lightsManager = make_shared<GPULightsManager>();

    camera = make_shared<GPUCamera>(setup.observador, setup.vrp, setup.vup, setup.fov, setup.zNear, setup.zFar,
                                        setup.viewportWidth, setup.viewportHeight);

    // Creació de l'escena
    scene = make_shared<GPUScene>();
    scene->setCamera(camera);
    scene->setLightManager(lightsManager);
    refreshFromSetup();
}

void GLWidget::paintGL()
{
    glClear(GL_COLOR_BUFFER_BIT | GL_DEPTH_BUFFER_BIT);

    // En el cas d'usar textures, cal reactivar la textura
    if (shader->useTexture()
        && scene->isTextured() ) {
        scene->rebindTexture();
    }

    // Dibuixar l'escena
    scene->draw();
}

void GLWidget::initShadersGPU()
{
    GPUShaderFactory::getInstance().initGPUShaders();
    shader = GPUShaderFactory::getInstance().getDefaultShader();
}

void GLWidget::activateShader(const char* typeShader, const char* nameTexture) {

    shader = GPUShaderFactory::getInstance().getShader(typeShader);
    

    // Activar el nou shader i pas de la informació de l'escena a la GPU
    
    shader->use();
    if ( shader->useTexture() && nameTexture != NULL && nameTexture[0] != '\0') {
        scene->initTextureGL(nameTexture);
        currentTextureName = nameTexture;
    }

    scene->toGPU(shader->getId());
    scene->aplicaTG(transform);
}

void GLWidget::reloadShaders()
{
    const char* shaderType = shader->getName();
    initShadersGPU();
    activateShader(shaderType, currentTextureName.c_str());
}

// Funcions de control del mouse

void GLWidget::mousePressEvent(GLFWwindow* window, int button, int action, int mods)
{
    if (button == GLFW_MOUSE_BUTTON_LEFT) {
        if (action == GLFW_PRESS) {
            mousePressed = true;
            glfwGetCursorPos(window, &lastMouseX, &lastMouseY);
        } else if (action == GLFW_RELEASE) {
            mousePressed = false;
        }
    }
}

void GLWidget::mouseMoveEvent(GLFWwindow* window, double xpos, double ypos)
{
    if (mousePressed) {
        double dx = xpos - lastMouseX;
        double dy = ypos - lastMouseY;

        lastMouseX = xpos;
        lastMouseY = ypos;
       
        transform = glm::mat4(1.0f);
       
        // Update rotation angles based on mouse movement
        if (setup.mouseMode ==1) {
            float newXRot = xRot + float(dy * setup.sensitivityAmount);  // Reduced sensitivity for smoother rotation
            float newYRot = yRot + float(dx * setup.sensitivityAmount);  // Reduced sensitivity for smoother rotation

            setXRotation(newXRot);
            setYRotation(newYRot);           
            
        } 
        // TO DO - Implementar la translació amb el ratolí

        else if (setup.mouseMode == 0) { // 0 = Translació
            // Multipliquem per un factor més petit perquè el moviment no sigui brusc
            xTrans += float(dx * 0.01f);
            yTrans -= float(dy * 0.01f); 
        }

        transform = glm::translate(transform, glm::vec3(xTrans, yTrans, 0.0f));
        
        transform = glm::rotate(transform, zRot, glm::vec3(0.0f, 0.0f, 1.0f));
        transform = glm::rotate(transform, xRot, glm::vec3(1.0f, 0.0f, 0.0f));
        transform = glm::rotate(transform, yRot, glm::vec3(0.0f, 1.0f, 0.0f));
        
        // Enviar la matriu de transformació a la GPU
        scene->setTGLastObject(transform);
    
    }
}

// Funcions per a la GUI

void GLWidget::setXRotation(float angle)
{
    // Normalize to [0, 360)
    angle = fmod(angle, 360.0f);
    if (angle < 0) angle += 360.0f;
    
    if (fabs(angle - xRot) > 0.01f) {
        xRot = angle;
    }
}

void GLWidget::setYRotation(float angle)
{
    // Normalize to [0, 360)
    angle = fmod(angle, 360.0f);
    if (angle < 0) angle += 360.0f;
    
    if (fabs(angle - yRot) > 0.01f) {
        yRot = angle;
    }
}

void GLWidget::setZRotation(float angle)
{
    // Normalize to [0, 360)
    angle = fmod(angle, 360.0f);
    if (angle < 0) angle += 360.0f;
    
    if (fabs(angle - zRot) > 0.01f) {
        zRot = angle;
    }
}

int GLWidget::getRenderMode() const {
    return setup.renderMode;
}

void GLWidget::setRenderMode(int mode) {
    setup.renderMode = mode;
}

void GLWidget::updateCamera() {
    scene->updateCamera(setup.observador, setup.vrp, setup.vup, setup.fov, setup.zNear, setup.zFar);
}

void GLWidget::updateMaterial() {
    if (scene) {
        scene->updateMaterialLastObject(setup.ambientColor, setup.diffuseColor, setup.specularColor, setup.shininess);
    }
}

void GLWidget::updateGlobalAmbientLight() {
    scene->updateAmbientLight(setup.lightAmbientGlobal);
}

// Actualitza totes les llums, per què una ha estat activada o desactivada 
// o per què s'ha esborrat alguna de les llums
void GLWidget::updateAllLights() {
    scene->updateAllLights(shader->getId(), setup.lights);    
}

// Només han canviat alguna propietat de la llum que està a 'index' de la taula i està activa
void GLWidget::updateSingleLight(int index) {
    
    // Update this specific light in the shader    
    scene->updateSingleLight(shader->getId(), setup.lights[index], index);
       
}

void GLWidget::updateBackground() {

    // Color background
    glClearColor(setup.backgroundColor.r, setup.backgroundColor.g, setup.backgroundColor.b, 1.0f);
}


// Other existing methods...

void GLWidget::addCube() {

    // 1. Inicialitzem les matrius per al nou objecte 
    xTrans = 0.0f; yTrans = 0.0f;
    xRot = 0.0f; yRot = 0.0f; zRot = 0.0f;
    transform = glm::mat4(1.0f);


    auto c = new GPUCub();
    c->make();

    // Li posem un material i shader a l'objecte carregat.
    auto material = make_shared<GPUMaterial>(setup.ambientColor, setup.diffuseColor, setup.specularColor, setup.shininess);
    material->setShader(shader);
    c->setMaterial(material);

    scene->addObject(shared_ptr<GPUObject>(c));

    // Actualitzem la GPU amb el nou objecte
    scene->lastObjectToGPU(shader->getId());
    scene->aplicaTG(transform);
}

void GLWidget::loadObject(const char* filename) {

    // 1. Inicialitzem les matrius per al nou objecte 
    xTrans = 0.0f; yTrans = 0.0f;
    xRot = 0.0f; yRot = 0.0f; zRot = 0.0f;
    transform = glm::mat4(1.0f);

    // Carregar un objecte des d'un fitxer i afegir-lo a l'escena
    auto mesh = make_shared<GPUMesh>(filename);
    mesh->make();

    // Li passem un material i shader a l'objecte carregat.
    auto material = make_shared<GPUMaterial>(setup.ambientColor, setup.diffuseColor, setup.specularColor, setup.shininess);
    material->setShader(shader);
    mesh->setMaterial(material);

    scene->addObject(shared_ptr<GPUObject>(mesh));

    // Actualitzar la GPU amb el nou objecte
    scene->lastObjectToGPU(shader->getId());
    scene->aplicaTG(transform);
}

bool GLWidget::loadScene(const char* filename) {
    try {
        DataService::getInstance().loadFromFile(filename, *scene, setup);

        refreshFromSetup();
        updateBackground();

        scene->toGPU(shader->getId());
        scene->aplicaTG(transform);
        std::cout << "Escena carregada: " << filename << std::endl;
        return true;
    } catch (const std::exception& e) {
        std::cerr << "Error carregant escena: " << e.what() << std::endl;
        return false;
    }
}



void GLWidget::reset() {
    // Reset the scene
    scene->clearObjects();  
    activateShader("Color", NULL);  
    scene->toGPU(shader->getId());
}

void GLWidget::setLastObjectShader(const char *typeShader, const char *nameTexture){
    if (!scene) return;
    
    scene->setLastObjectShader(typeShader, nameTexture);
}

void GLWidget::refreshFromSetup()
{
    lightsManager->clear();
    lightsManager->setAmbientLight(setup.lightAmbientGlobal);
    for (auto &l : setup.lights) {
        lightsManager->addLight(make_shared<GPUPointLight>(l));
    }

    camera->updateCamera(setup.observador,
                         setup.vrp,
                         setup.vup,
                         setup.fov,
                         setup.zNear,
                         setup.zFar);
    scene->setCamera(camera);
    scene->setLightManager(lightsManager);
}

// Mètodes per guardar els renders actuals a imatges
void GLWidget::saveCurrentRender(const char* filename, bool /*includeGUI*/)
{
    // includeGUI means ImGui has already been rendered to the backbuffer before this call.
    // We just read whatever is in the backbuffer.
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    int w = viewport[2];
    int h = viewport[3];

    Image img(w, h, 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, w, h, GL_RGB, GL_UNSIGNED_BYTE, img.getData());
    img.saveImage(filename);
    std::cout << "Render exportat a: " << filename << std::endl;
}

void GLWidget::requestExport(const char* filename, bool includeGUI)
{
    pendingExportFile    = filename;
    pendingExportWithGUI = includeGUI;
}