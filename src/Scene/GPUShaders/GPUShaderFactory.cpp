#include "GPUShaderFactory.hpp"

shared_ptr<GPUShader> GPUShaderFactory::createShader(SHADER_TYPES t)
{
    auto it = shaderCache.find(t);
    if (it != shaderCache.end()) {
        return it->second;
    }

    shared_ptr<GPUShader> s;

    switch (t)
    {
    case COLOR:
        s = make_shared<GPUShader>("Color", "vshader1.glsl", "fshader1.glsl");
        break;
    case GOURAUD:
        s = make_shared<GPUShader>("Gouraud", "vshader_gouraud.glsl", "fragment_gouraud.glsl");
        break;
    case TOON:
        s = make_shared<GPUShader>("Toon", "vshader_toon.glsl", "fragment_toon.glsl");
        break;
    case TEXTURE:
        s = make_shared<GPUShader>("Texture", "vshader2.glsl", "fshader2.glsl", true);
        break;
    case MATERIAL:
        s = make_shared<GPUShader>("Material", "vertex_material.glsl", "fragment_material.glsl");
        break;
    case NORMAL: 
        s = make_shared<GPUShader>("Normal", "vertex_normal.glsl", "fragment_normal.glsl");
        break;
    case PHONG: 
        s = make_shared<GPUShader>("Phong", "vertex_phong.glsl", "fragment_phong.glsl");
        break;
    case TEXTURE_PHONG: 
        s = make_shared<GPUShader>("TexturePhong", "vshader_texphong.glsl", "fshader_texphong.glsl", true); 
        break;
    default:
        break;
    }

    if (s) {
        shaderCache[t] = s;
    }

    return s;
}

void GPUShaderFactory::initGPUShaders() 
{
    shaderCache.clear();
    createShader(GPUShaderFactory::COLOR);
    createShader(GPUShaderFactory::TEXTURE);
    createShader(GPUShaderFactory::MATERIAL);
    createShader(GPUShaderFactory::NORMAL);
    createShader(GPUShaderFactory::PHONG);
    createShader(GPUShaderFactory::TEXTURE_PHONG);
    createShader(GPUShaderFactory::GOURAUD);
    createShader(GPUShaderFactory::TOON);
}

shared_ptr<GPUShader> GPUShaderFactory::createShader(const nlohmann::json &j, SHADER_TYPES t)
{
    if (j.contains("shader") && j["shader"].is_string()) {
        return createShader(getIndexType(j["shader"].get<std::string>()));
    }

    return createShader(t);
}

std::vector<shared_ptr<GPUShader>> GPUShaderFactory::getInitializedShaders() const
{
    std::vector<shared_ptr<GPUShader>> shaders;
    shaders.reserve(shaderCache.size());

    for (const auto &entry : shaderCache) {
        if (entry.second) {
            shaders.push_back(entry.second);
        }
    }

    return shaders;
}

GPUShaderFactory::SHADER_TYPES GPUShaderFactory::getIndexType(shared_ptr<GPUShader> o)
{
    if (o == nullptr || o->getName() == nullptr) {
        return COLOR;
    }

    return getIndexType(o->getName());
}

GPUShaderFactory::SHADER_TYPES GPUShaderFactory::getIndexType(const std::string &s)
{
    if (s == "Normal" || s == "NORMAL") {
        return NORMAL;
    }

    if (s == "Texture" || s == "TEXTURE") {
        return TEXTURE;
    }

    if (s == "Material" || s == "MATERIAL") {
        return MATERIAL;
    }

    if (s == "Phong" || s == "PHONG") {
        return PHONG;
    }

    if (s == "TexturePhong" || s == "TEXTUREPHONG") {
        return TEXTURE_PHONG;
    }
    if (s == "Gouraud" || s == "GOURAUD") {
        return GOURAUD;
    }
    if (s == "Toon" || s == "TOON") {
        return TOON;
    }

    return COLOR;
}