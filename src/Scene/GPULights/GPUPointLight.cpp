#include "GPUPointLight.hpp"

#include <string>

GPUPointLight::GPUPointLight(vec3 posicio, vec3 Ia, vec3 Id, vec3 Is): GPULight(Ia, Id, Is) {
    this->pos = posicio;
    this->a = 0.0f;
    this->b = 0.0f;
    this->c = 0.0f;
}

GPUPointLight::GPUPointLight(vec3 posicio, vec3 Ia, vec3 Id, vec3 Is, float a, float b, float c): GPULight(Ia, Id, Is) {
    this->pos = posicio;
    this->a = a;
    this->b = b;
    this->c = c;
}

GPUPointLight::GPUPointLight(vec3 posicio, vec3 Ia, vec3 Id, vec3 Is, float a, float b, float c, bool isEnabled): GPULight(Ia, Id, Is, isEnabled) {
    this->pos = posicio;
    this->a = a;
    this->b = b;
    this->c = c;
}

vec3 GPUPointLight::vectorL(vec3 point) {
    return normalize(pos - point);
}

float GPUPointLight::attenuation(vec3 point) {
    if (abs(a)<DBL_EPSILON && abs(b)<DBL_EPSILON  && abs(c)<DBL_EPSILON) {
        //Si tots els coeficients son 0 considerem que no hi ha atenuacio
        return 1.0f;
    }
    //Calculem la distancia entre el punt i la posicio de la llum
    float d = distance(point, pos);
    return 1.0f/(c*d*d + b*d + a);
}

float GPUPointLight::distanceToLight(vec3 point) {
    return distance(point, pos);
}

void GPUPointLight:: toGPU(GLuint pr) {
    GPULight::toGPU(pr);
}

void GPUPointLight::updateToGPU(int index) {
    if (program == 0 || index < 0) {
        return;
    }

    GPULight::updateToGPU(index);

    const std::string base = "pointLights[" + std::to_string(index) + "]";
    auto posLoc = glGetUniformLocation(program, (base + ".pos").c_str());
    if (posLoc != -1) glUniform3fv(posLoc, 1, glm::value_ptr(pos));

    auto aLoc = glGetUniformLocation(program, (base + ".a").c_str());
    if (aLoc != -1) glUniform1f(aLoc, a);

    auto bLoc = glGetUniformLocation(program, (base + ".b").c_str());
    if (bLoc != -1) glUniform1f(bLoc, b);

    auto cLoc = glGetUniformLocation(program, (base + ".c").c_str());

    if (cLoc != -1) glUniform1f(cLoc, c);
}
