#pragma once

#include <random>
#include <memory>

#include "GPUGeometricObjects/GPUObject.hpp"
#include "GPUGeometricObjects/GPUObjectsManager.hpp"
#include "GPULights/GPULightsManager.hpp"
#include "GPULights/GPUPointLight.hpp"
#include "GPUMaterial/GPUMaterial.hpp"
#include "GPUCamera.hpp"
#include "GPUShaders/GPUShader.hpp"
#include "GPUShaders/GPUShaderFactory.hpp"
#include "Utilities/GPUConnectable.hpp"

#include <stdlib.h>
#include <iostream>

using namespace std;

class GPUScene: public GPUConnectable
{

    // Gestor d'objectes de l'escena
    shared_ptr<GPUObjectsManager> objectsManager;
    // Lights of the scene
    shared_ptr<GPULightsManager> lightsManager;
    // Camera 
    shared_ptr<GPUCamera> camera;

    void updateLightsUniforms();
    void updateCameraUniforms();

public:
    GPUScene();

    virtual ~GPUScene() {};

    void setCamera(shared_ptr<GPUCamera> c);
    void setLightManager(shared_ptr<GPULightsManager> l);
    
    
    void addLight(shared_ptr<GPUPointLight> l) { lightsManager->addLight(l); updateLightsUniforms(); }
    void addObject (shared_ptr<GPUObject> obj) { objectsManager->addObject(obj);}

    void updateAmbientLight(glm::vec3 ambient);
    void updateAllLights(GLuint program, vector<GPUPointLight> lights);
   
    void updateSingleLight(GLuint program, GPUPointLight &light, int index);
    void setObjectsManager(shared_ptr<GPUObjectsManager> obj);
    
    void updateCamera(glm::vec3 lookfrom, glm::vec3 lookat, glm::vec3 vup, float vfov, float dant, float dpost);

    void updateMaterialLastObject(glm::vec3 ambient, glm::vec3 diffuse, glm::vec3 specular, float shininess) {
        if (!objectsManager) {
            return;
        }

        auto lastObject = objectsManager->getLastObject();
        if (!lastObject) {
            return;
        }

        auto material = lastObject->getMaterial();
        if (!material) {
            material = make_shared<GPUMaterial>();
            material->setShader(GPUShaderFactory::getInstance().getDefaultShader());
            lastObject->setMaterial(material);
        }

        material->Ka = ambient;
        material->Kd = diffuse;
        material->Ks = specular;
        material->shininess = shininess;

        auto shader = material->getShader();
        if (!shader) {
            shader = GPUShaderFactory::getInstance().getDefaultShader();
            material->setShader(shader);
        }

        shader->use();
        objectsManager->lastObjectToGPU(shader->getId());
        if (camera) {
            camera->toGPU(shader->getId());
        }
        if (lightsManager) {
            lightsManager->toGPU(shader->getId());
        }
    }

    void lastObjectToGPU(GLuint program) {
        objectsManager->lastObjectToGPU(program);
    }
    void toGPU(GLuint program) override;
    void draw() override;

    void clearObjects() {
        objectsManager->clear();        
    }
    bool isTextured() { return objectsManager->isTextured(); };
    void rebindTexture() { objectsManager->rebindTexture(); };
    void initTextureGL(const char *nomTextura) { objectsManager->initTextureGL(nomTextura); };
    
    void aplicaTG(glm::mat4 m);

    void setTGLastObject(glm::mat4 m) {
        if (objectsManager) {
            objectsManager->setTGLastObject(m);
        }
    }

    void setLastObjectShader(const char *typeShader, const char *nameTexture) {
        if (!objectsManager) {
            return;
        }

        objectsManager->setLastObjectShader(typeShader, nameTexture);

        auto lastObject = objectsManager->getLastObject();
        if (!lastObject || !lastObject->getMaterial() || !lastObject->getMaterial()->getShader()) {
            return;
        }

        auto shader = lastObject->getMaterial()->getShader();
        shader->use();
        objectsManager->lastObjectToGPU(shader->getId());
        if (camera) {
            camera->toGPU(shader->getId());
        }
        if (lightsManager) {
            lightsManager->toGPU(shader->getId());
        }
    }
};
