#pragma once

#include <vector>

#include "Scene/GPUGeometricObjects/GPUObject.hpp"
#include "Scene/GPUGeometricObjects/GPUMesh.hpp"
#include "Scene/GPUGeometricObjects/GPUCub.hpp"
#include "Scene/GPUMaterial/GPUMaterial.hpp"
#include "Scene/GPUMaterial/GPUMaterialFactory.hpp"
#include "Scene/GPUShaders/GPUShaderFactory.hpp"
#include <memory>

using namespace std;

class GPUObjectsManager : public GPUConnectable
{

    void updateModelMatrix();

public:

    GPUObjectsManager();
        glm::mat4 modelMatrix = glm::mat4(1.0f);

    
    virtual ~GPUObjectsManager();
   

    // Vector d'objectes continguts a l'escena
    std::vector<shared_ptr<GPUObject>> objects;
    std::vector<shared_ptr<GPUObject>> getObjects() {return objects;}
    void clear();
    void addObject(shared_ptr<GPUObject> obj);

    void setMaterialLastObject(shared_ptr<GPUMaterial> m);
    void lastObjectToGPU(GLuint program);
    shared_ptr<GPUObject> getLastObject() {
        if (objects.empty()) {
            return nullptr;
        }
        return objects.back();
    }
    
    void toGPU (GLuint p) override;
    void draw() override;  

    bool isTextured() { 
        for (auto obj : objects) {
            if (obj->isTextured()) return true;
        }
        return false;
    };

    void rebindTexture() {
        for (auto obj : objects) {
            if (obj->isTextured()) obj->rebindTexture();
        }
    };

    void initTextureGL(const char *nomTextura) {
        for (auto obj : objects) {
            if (obj->isTextured()) obj->initTextureGL(nomTextura);
        }
    };

    void aplicaTG(glm::mat4 m)
    {
        modelMatrix = m;
        updateModelMatrix();
    }   

    void setTGLastObject(glm::mat4 m) {
        if (!objects.empty()) {
            objects.back()->aplicaTG(m);
        }
    }

    void setLastObjectShader(const char *typeShader, const char *nameTexture) {
        if (objects.empty() || typeShader == nullptr) {
            return;
        }

        auto lastObject = objects.back();
        if (!lastObject) {
            return;
        }

        auto material = lastObject->getMaterial();
        if (!material) {
            material = GPUMaterialFactory::getInstance().createMaterial(GPUMaterialFactory::DEFAULT);
            lastObject->setMaterial(material);
        }

        shared_ptr<GPUShader> shader = GPUShaderFactory::getInstance().getShader(typeShader);
        if (!shader) {
            return;
        }

        material->setShader(shader);

        if (shader->useTexture() && nameTexture != nullptr && nameTexture[0] != '\0') {
            lastObject->initTextureGL(nameTexture);
        }
    }
};

