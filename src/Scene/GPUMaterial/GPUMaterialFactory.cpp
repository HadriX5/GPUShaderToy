#include "GPUMaterialFactory.hpp"

#include <stdexcept>

#include "Scene/GPUShaders/GPUShaderFactory.hpp"

shared_ptr<GPUMaterial> GPUMaterialFactory::createMaterial(MATERIAL_TYPES t)
{
    shared_ptr<GPUMaterial> m;
    shared_ptr<GPUShader> shader = GPUShaderFactory::getInstance().createShader(GPUShaderFactory::COLOR);

    switch (t)
    {
    case DEFAULT:
        m = make_shared<GPUMaterial>();
        m->setShader(shader);
        break;
    default:
        break;
    }

    return m;
}

shared_ptr<GPUMaterial> GPUMaterialFactory::createMaterial(vec3 a, vec3 d, vec3 s, float beta, float opacity, MATERIAL_TYPES t)
{
    shared_ptr<GPUMaterial> m;
    shared_ptr<GPUShader> shader = GPUShaderFactory::getInstance().createShader(GPUShaderFactory::COLOR);

    switch (t)
    {
    case DEFAULT:
        m = make_shared<GPUMaterial>(a, d, s, beta);
        m->opacity = opacity;
        m->setShader(shader);
        break;
    default:
        break;
    }

    return m;
}

shared_ptr<GPUMaterial> GPUMaterialFactory::createMaterial(const nlohmann::json &j, MATERIAL_TYPES t)
{
    shared_ptr<GPUMaterial> m;
    shared_ptr<GPUShader> shader = GPUShaderFactory::getInstance().createShader(GPUShaderFactory::COLOR);

    switch (t)
    {
    case DEFAULT:
    {
        if (j.contains("ka") && (!j["ka"].is_array() || j["ka"].size() != 3)) {
            throw invalid_argument("JSON object does not contain a valid 'ka' field for GPUMaterial");
        }

        if (j.contains("kd") && (!j["kd"].is_array() || j["kd"].size() != 3)) {
            throw invalid_argument("JSON object does not contain a valid 'kd' field for GPUMaterial");
        }

        if (j.contains("ks") && (!j["ks"].is_array() || j["ks"].size() != 3)) {
            throw invalid_argument("JSON object does not contain a valid 'ks' field for GPUMaterial");
        }

        if (j.contains("shininess") && !j["shininess"].is_number()) {
            throw invalid_argument("JSON object does not contain a valid 'shininess' field for GPUMaterial");
        }

        if (j.contains("opacity") && !j["opacity"].is_number()) {
            throw invalid_argument("JSON object does not contain a valid 'opacity' field for GPUMaterial");
        }

        vec3 ka(0.1f, 0.1f, 0.1f);
        vec3 kd(0.8f, 0.8f, 0.8f);
        vec3 ks(0.5f, 0.5f, 0.5f);
        float shininess = 10.0f;
        float opacity = 1.0f;

        if (j.contains("ka")) {
            ka = vec3(j["ka"][0].get<float>(), j["ka"][1].get<float>(), j["ka"][2].get<float>());
        }

        if (j.contains("kd")) {
            kd = vec3(j["kd"][0].get<float>(), j["kd"][1].get<float>(), j["kd"][2].get<float>());
        }

        if (j.contains("ks")) {
            ks = vec3(j["ks"][0].get<float>(), j["ks"][1].get<float>(), j["ks"][2].get<float>());
        }

        if (j.contains("shininess")) {
            shininess = j["shininess"].get<float>();
        }

        if (j.contains("opacity")) {
            opacity = j["opacity"].get<float>();
        }

        if (j.contains("shader") && j["shader"].is_string()) {
            shader = GPUShaderFactory::getInstance().createShader(
                GPUShaderFactory::getInstance().getIndexType(j["shader"].get<std::string>()));
        }

        m = make_shared<GPUMaterial>(ka, kd, ks, shininess);
        m->opacity = opacity;
        m->setShader(shader);
        break;
    }
    default:
        break;
    }

    return m;
}
