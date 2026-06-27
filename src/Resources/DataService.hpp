#pragma once

#include <memory>
#include <string>
#include <unordered_map>
#include <vector>

#include <nlohmann/json.hpp>

#include "GPUSetup.hpp"
#include "Scene/GPUScene.hpp"
#include "Scene/GPUMaterial/GPUMaterial.hpp"

class DataService {
private:
    DataService() = default;

public:
    DataService(DataService&) = delete;
    DataService& operator=(const DataService&) = delete;

    static DataService& getInstance() {
        static DataService instance;
        return instance;
    }

    void loadFromFile(const std::string& filePath, GPUScene& scene, GPUSetup& setup);

    std::string getResourcePath(const std::string& relativePath);
    static std::string getShaderPath(const std::string& shaderFileName) {
        return getInstance().getResourcePath("GPUshaders/" + shaderFileName);
    }


private:
    nlohmann::json parseContent(const std::string& filePath) const;

    std::shared_ptr<GPUMaterial> buildMaterial(const nlohmann::json& materialJson) const;

    std::shared_ptr<GPUObject> buildObject(
        const nlohmann::json& objectJson,
        const std::unordered_map<std::string, std::shared_ptr<GPUMaterial>>& materials,
        const std::string& sceneFilePath) const;

    std::string resolvePath(const std::string& rawPath, const std::string& sceneFilePath) const;

    glm::vec3 readVec3(const nlohmann::json& j, const char* field, const glm::vec3& fallback) const;
    glm::mat4 buildObjectTransform(const nlohmann::json& transformJson) const;
};
