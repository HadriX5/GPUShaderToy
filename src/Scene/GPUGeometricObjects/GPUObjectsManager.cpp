#include "GPUObjectsManager.hpp"
#include "Scene/GPUShaders/GPUShaderFactory.hpp"
#include "Scene/GPUMaterial/GPUMaterialFactory.hpp"


GPUObjectsManager::GPUObjectsManager()
{
    objects.clear();
   
}
/**
 * @brief Scene::~Scene
 */
GPUObjectsManager::~GPUObjectsManager() {
    objects.clear();
}

/**
 * @brief GPUObjectsManager::addObject
 * @param obj
 */
void GPUObjectsManager::addObject(shared_ptr<GPUObject> obj) {
    objects.push_back(obj);
}

void GPUObjectsManager::clear() {
    objects.clear();
}

/**
 * @brief GPUObjectsManager::toGPU
 */
void GPUObjectsManager::toGPU(GLuint p) {
    program = p;
    for(unsigned int i = 0; i < objects.size(); i++){
        objects.at(i)->toGPU(p);
    }
}

void GPUObjectsManager::lastObjectToGPU(GLuint program) {
    if (objects.size() > 0) {
        objects.at(objects.size()-1)->toGPU(program);
    }
}

/**
 * @brief GPUObjectsManager::draw
 */
void GPUObjectsManager::draw() {
    // Activem el shader del material de cada objecte
    for (auto& obj : objects) {
        auto material = obj->getMaterial();

        if (material && material->getShader()) {
            auto shader = material->getShader();
            shader->use();
            obj->setActiveProgram(shader->getId());
        }
        
        obj->draw();
    }
}

void GPUObjectsManager::setMaterialLastObject(shared_ptr<GPUMaterial> m) {
    // Modifica el material de l'últim objecte afegit a l'escena
    if (objects.size() > 0) {
        objects.at(objects.size()-1)->setMaterial(m);
    }
}


void GPUObjectsManager::updateModelMatrix() {
        GLuint modelMatrixLoc = glGetUniformLocation(program, "modelMatrix");
        glUniformMatrix4fv(modelMatrixLoc, 1, GL_FALSE, glm::value_ptr(modelMatrix));            
}
