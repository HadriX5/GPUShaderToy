#include "GPULight.hpp"

#include <string>

void GPULight::toGPU(GLuint p) {
    // Guardem el programa actiu; l'enviament concret es fa per index.
    program = p;
}

void GPULight::updateToGPU(int index) {
    if (program == 0 || index < 0) {
        return;
    }

    const std::string base = "pointLights[" + std::to_string(index) + "]";
    auto IaLoc = glGetUniformLocation(program, (base + ".Ia").c_str());
    if (IaLoc != -1) glUniform3fv(IaLoc, 1, glm::value_ptr(Ia));

    auto IdLoc = glGetUniformLocation(program, (base + ".Id").c_str());
    if (IdLoc != -1) glUniform3fv(IdLoc, 1, glm::value_ptr(Id));
    
    auto IsLoc = glGetUniformLocation(program, (base + ".Is").c_str());
    if (IsLoc != -1) glUniform3fv(IsLoc, 1, glm::value_ptr(Is));

    auto enabledLoc = glGetUniformLocation(program, (base + ".enabled").c_str());
    if (enabledLoc != -1) glUniform1i(enabledLoc, enabled ? 1 : 0);
}
