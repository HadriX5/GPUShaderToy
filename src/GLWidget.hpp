#pragma once

#include <GL/glew.h>
#include "glm/glm.hpp"
#include "glm/gtc/matrix_transform.hpp"
#include "glm/gtc/type_ptr.hpp"
#include <string>
#include <fstream>
#include <sstream>
#include <iostream>
#include <vector>
#include <memory>
#include <filesystem>

#include "Scene/GPUShaders/GPUShader.hpp"
#include "Scene/GPUScene.hpp"
#include "Scene/GPUCamera.hpp"
#include "Scene/GPULights/GPULightsManager.hpp"
#include "GPUSetup.hpp"

using namespace glm;

class GLWidget 
{
public:
    GLWidget(int w, int h);
    ~GLWidget();

    // Funcions bàsiques de l'OpenGL
    void initializeGL();
    void paintGL();

    // Control de les rotacions
    void  setXRotation(float angle);
    void  setYRotation(float angle);
    void  setZRotation(float angle);
    float getXRotation() const { return xRot; }
    float getYRotation() const { return yRot; }
    float getZRotation() const { return zRot; }
    
    // Managament dels shaders
    void   initShadersGPU(); // inicialitza tots els parells de shaders 
    void   reloadShaders();
    
    // Mouse control
    void mousePressEvent(GLFWwindow* window, int button, int action, int mods);
    void mouseMoveEvent(GLFWwindow* window, double xpos, double ypos);
    

    // Configuration access
    GPUSetup& getSetup() { return setup; }
    
    // GPUMaterial update
    void updateMaterial();
    
    // Camera update
    void updateCamera();
    
    // Lights update
    void updateAllLights();
    void updateGlobalAmbientLight();
    void updateSingleLight(int index);
    
    // Render mode
    void setRenderMode(int mode);
    int  getRenderMode() const;
    
    // Background
    void updateBackground();


    // Funcions de càrrega d'objectes
    void loadObject(const char* filename) ;
    bool loadScene(const char* filename);
    void addCube();
    void reset();
    void setLastObjectShader(const char *typeShader, const char *nameTexture = nullptr);

    // Export render
    void saveCurrentRender(const char* filename, bool includeGUI = false);
    void requestExport(const char* filename, bool includeGUI = false);
    bool hasPendingExport() const  { return !pendingExportFile.empty(); }
    bool getPendingExportWithGUI() const { return pendingExportWithGUI; }
    const std::string& getPendingExportFile() const { return pendingExportFile; }
    void clearPendingExport()      { pendingExportFile.clear(); }
private:

    // Objectes de l'escena
    shared_ptr<GPUScene> scene;
    shared_ptr<GPUCamera> camera;
    shared_ptr<GPULightsManager> lightsManager;
    

    // Estat de les rotacions i translacions
    float xRot; // en graus
    float yRot;
    float zRot;

    float xTrans = 0.0f;
    float yTrans = 0.0f;
    
    glm::mat4 transform;

    shared_ptr<GPUShader> shader;       // shader ACTIU

    string currentTextureName;

    // Mouse control
    bool   mousePressed;
    double lastMouseX;
    double lastMouseY;
    
    // Configuration
    GPUSetup setup;

    // Export state
    std::string pendingExportFile;
    bool        pendingExportWithGUI = false;

    // Funcions de suport a l'OpenGL
    void setupOpenGLFeatures();
    void activateShader(const char *typeShader, const char *nameTexture);
    void refreshFromSetup();

    // Funcions de construcció dels vertexs dels objectes de l'escena a passar a la GPU
    void  initScene();

    // Normalitza l'angle en radians entre [0, 2π)
    float normalizeAngle(float angle) {
        return angle - 2.0f * M_PI * floor(angle / (2.0f * M_PI));
    }
};
