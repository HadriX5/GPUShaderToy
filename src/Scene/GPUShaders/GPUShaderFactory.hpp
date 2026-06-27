#pragma once

#include <memory>
#include <string>
#include <vector>
#include <unordered_map>

#include <nlohmann/json.hpp>

#include "GPUShader.hpp"

using namespace std;
using nlohmann::json;

class GPUShaderFactory
{
    GPUShaderFactory() {};

public:
    typedef enum SHADER_TYPES
    {
        COLOR,
        MATERIAL,
        NORMAL,
        TEXTURE,
        PHONG,
        TEXTURE_PHONG,
        GOURAUD,
        TOON,
    } SHADER_TYPES;

private:
    std::unordered_map<SHADER_TYPES, shared_ptr<GPUShader>> shaderCache;
    SHADER_TYPES defaultShaderType = COLOR;

public:

    static GPUShaderFactory &getInstance()
    {
        static GPUShaderFactory instance;
        return instance;
    }

    shared_ptr<GPUShader> createShader(SHADER_TYPES t);
    shared_ptr<GPUShader> createShader(const std::string &s);
    shared_ptr<GPUShader> createShader(const nlohmann::json &j, SHADER_TYPES t);
    std::vector<shared_ptr<GPUShader>> getInitializedShaders() const;

    SHADER_TYPES getIndexType(shared_ptr<GPUShader> o);
    SHADER_TYPES getIndexType(const std::string &s);

    void initGPUShaders();

    void setDefaultShaderType(SHADER_TYPES t) {
        defaultShaderType = t;
    }

    shared_ptr<GPUShader> getDefaultShader() {
        return createShader(defaultShaderType);
    }

    shared_ptr<GPUShader> getShader(SHADER_TYPES t) {        
        return createShader(t);
    }
    shared_ptr<GPUShader> getShader(const std::string &s) {
        return createShader(getIndexType(s));
    }
};