#pragma once

#include <memory>
#include <string>

#include <nlohmann/json.hpp>

#include "GPUMaterial.hpp"

using namespace std;
using nlohmann::json;

class GPUMaterialFactory
{
    GPUMaterialFactory() {};

public:
    typedef enum MATERIAL_TYPES
    {
        DEFAULT,
    } MATERIAL_TYPES;

    static GPUMaterialFactory &getInstance()
    {
        static GPUMaterialFactory instance;
        return instance;
    }

    shared_ptr<GPUMaterial> createMaterial(MATERIAL_TYPES t);
    shared_ptr<GPUMaterial> createMaterial(vec3 a, vec3 d, vec3 s, float beta, float opacity, MATERIAL_TYPES t);
    shared_ptr<GPUMaterial> createMaterial(const nlohmann::json &j, MATERIAL_TYPES t);
};