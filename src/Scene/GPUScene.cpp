#include "GPUScene.hpp"
#include "GPUShaders/GPUShaderFactory.hpp"

GPUScene::GPUScene() {
    camera = make_shared<GPUCamera>(800,600);
    objectsManager = make_shared<GPUObjectsManager>();
}

void GPUScene::setCamera(shared_ptr<GPUCamera> c) {
    camera = c;
    updateCameraUniforms();
}

void GPUScene::setLightManager(shared_ptr<GPULightsManager> l) {
    lightsManager = l;
    updateLightsUniforms();
}

void GPUScene::updateAmbientLight(glm::vec3 ambient) {
    if (lightsManager) {
        lightsManager->setAmbientLight(ambient);
        updateLightsUniforms();
    }
}

void GPUScene::updateAllLights(GLuint program, vector<GPUPointLight> lights) {
    if (lightsManager) {
        lightsManager->updateAllLights(program, lights);
        updateLightsUniforms();
    }
}

void GPUScene::updateSingleLight(GLuint program, GPUPointLight &light, int index) {
    if (lightsManager) {
        lightsManager->updateSingleLight(program, light, index);
        const auto shaderInstances = GPUShaderFactory::getInstance().getInitializedShaders();
        for (const auto &shader : shaderInstances) {
            shader->use();
            lightsManager->toGPU(shader->getId());            
        }
    }
}

void GPUScene::setObjectsManager(shared_ptr<GPUObjectsManager> obj) {
    objectsManager = obj;
}

void GPUScene::updateCamera(glm::vec3 lookfrom, glm::vec3 lookat, glm::vec3 vup, float vfov, float dant, float dpost) {
    if (camera) {
        camera->updateCamera(lookfrom, lookat, vup, vfov, dant, dpost);
        updateCameraUniforms();
    }    
}

void GPUScene::toGPU(GLuint program) {
    this->program = program;
    objectsManager->toGPU(program);
    camera->toGPU(program);
    lightsManager->toGPU(program);
}

void GPUScene::draw() {    
    if (objectsManager) {
        objectsManager->draw();
    }
}

void GPUScene::aplicaTG(glm::mat4 m) {
    objectsManager->aplicaTG(m);    
}

void GPUScene::updateLightsUniforms() {
    if (!lightsManager) {
        return;
    }

    const auto shaderInstances = GPUShaderFactory::getInstance().getInitializedShaders();
    for (const auto &shader : shaderInstances) {
        if (!shader) {
            continue;
        }
        shader->use();
        lightsManager->toGPU(shader->getId());
    }
}

void GPUScene::updateCameraUniforms() {
    if (!camera) {
        return;
    }

    const auto shaderInstances = GPUShaderFactory::getInstance().getInitializedShaders();
    for (const auto &shader : shaderInstances) {
        if (!shader) {
            continue;
        }
        shader->use();
        camera->toGPU(shader->getId());
    }
}
