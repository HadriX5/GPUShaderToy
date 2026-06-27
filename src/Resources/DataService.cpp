#include "DataService.hpp"

#include <filesystem>
#include <fstream>
#include <stdexcept>

#include <glm/gtc/matrix_transform.hpp>

#include "Scene/GPUGeometricObjects/GPUCub.hpp"
#include "Scene/GPUGeometricObjects/GPUMesh.hpp"
#include "Scene/GPULights/GPUPointLight.hpp"
#include "Scene/GPUMaterial/GPUMaterialFactory.hpp"

namespace {

std::string normalizeRelative(const std::string& rawPath) {
    if (rawPath.empty()) {
        return rawPath;
    }

    std::string relative = rawPath;
    while (!relative.empty() && (relative.front() == '/' || relative.front() == '\\')) {
        relative.erase(relative.begin());
    }
    if (relative.rfind("./", 0) == 0) {
        relative = relative.substr(2);
    }

    // Scene files may already store paths prefixed with "resources/".
    // RESOURCES_DIR already points to that directory, so strip the prefix
    // to avoid building paths like ".../resources/resources/...".
    const std::string resourcesPrefix = "resources/";
    if (relative.rfind(resourcesPrefix, 0) == 0) {
        relative = relative.substr(resourcesPrefix.size());
    }

    return relative;
}

}  // namespace

std::string DataService::getResourcePath(const std::string& relativePath) {
    namespace fs = std::filesystem;
    
    // Use defined resources path in RESOURCES_PATH constant injected from CMake        
    fs::path normalizedRelative = normalizeRelative(relativePath);

    fs::path fromResources = (fs::path(RESOURCES_DIR) / normalizedRelative).lexically_normal();
    
    return fromResources.string();
}

void DataService::loadFromFile(const std::string& filePath, GPUScene& scene, GPUSetup& setup) {
    nlohmann::json j = parseContent(filePath);

    if (!j.is_object()) {
        throw std::runtime_error("DataService::loadFromFile: JSON root must be an object");
    }

    setup.backgroundColor = readVec3(j, "backgroundColor", setup.backgroundColor);

    if (j.contains("camera") && j["camera"].is_object()) {
        const nlohmann::json& jc = j["camera"];

        setup.observador = readVec3(jc, "lookFrom", setup.observador);
        setup.vrp = readVec3(jc, "lookAt", setup.vrp);
        setup.vup = readVec3(jc, "vup", setup.vup);

        if (jc.contains("vfov") && jc["vfov"].is_number()) {
            setup.fov = jc["vfov"].get<float>();
        }
        if (jc.contains("znear") && jc["znear"].is_number()) {
            setup.zNear = jc["znear"].get<float>();
        }
        if (jc.contains("zfar") && jc["zfar"].is_number()) {
            setup.zFar = jc["zfar"].get<float>();
        }
    }

    if (j.contains("lighting") && j["lighting"].is_object()) {
        const nlohmann::json& jl = j["lighting"];

        setup.lightAmbientGlobal = readVec3(jl, "globalAmbientLight", setup.lightAmbientGlobal);
        setup.lights.clear();

        if (jl.contains("lights") && jl["lights"].is_array()) {
            for (const auto& lightJson : jl["lights"]) {
                if (!lightJson.is_object()) {
                    continue;
                }

                std::string type = lightJson.value("type", "POINTLIGHT");
                if (type != "POINTLIGHT") {
                    continue;
                }

                glm::vec3 pos = readVec3(lightJson, "position", glm::vec3(0.0f, 5.0f, 0.0f));
                glm::vec3 Ia = readVec3(lightJson, "Ia", glm::vec3(0.1f, 0.1f, 0.1f));
                glm::vec3 Id = readVec3(lightJson, "Id", glm::vec3(0.8f, 0.8f, 0.8f));
                glm::vec3 Is = readVec3(lightJson, "Is", glm::vec3(1.0f, 1.0f, 1.0f));

                float a = lightJson.value("a", 0.0f);
                float b = lightJson.value("b", 0.0f);
                float c = lightJson.value("c", 1.0f);
                bool enabled = lightJson.value("enabled", true);

                setup.lights.emplace_back(pos, Ia, Id, Is, a, b, c, enabled);
                if (setup.lights.size() >= static_cast<size_t>(setup.maxLights)) {
                    break;
                }
            }
        }

        if (setup.lights.empty()) {
            setup.lights.push_back(GPUPointLight());
        }
    }

    std::unordered_map<std::string, std::shared_ptr<GPUMaterial>> materials;
    if (j.contains("materials") && j["materials"].is_array()) {
        for (const auto& materialJson : j["materials"]) {
            if (!materialJson.is_object() || !materialJson.contains("name") || !materialJson["name"].is_string()) {
                continue;
            }
            materials[materialJson["name"].get<std::string>()] = buildMaterial(materialJson);
        }
    }

    scene.clearObjects();

    if (j.contains("objects") && j["objects"].is_array()) {
        for (const auto& objectJson : j["objects"]) {
            if (!objectJson.is_object()) {
                continue;
            }

            std::shared_ptr<GPUObject> object = buildObject(objectJson, materials, filePath);
            if (object) {
                scene.addObject(object);
            }
        }
    }
}

nlohmann::json DataService::parseContent(const std::string& filePath) const {
    std::ifstream in(filePath);
    if (!in) {
        throw std::runtime_error("DataService::parseContent: cannot open file: " + filePath);
    }

    nlohmann::json j;
    try {
        in >> j;
    } catch (const nlohmann::json::parse_error& e) {
        throw std::runtime_error(std::string("DataService::parseContent: JSON parse error: ") + e.what());
    }

    return j;
}

std::shared_ptr<GPUMaterial> DataService::buildMaterial(const nlohmann::json& materialJson) const {
    return GPUMaterialFactory::getInstance().createMaterial(
        materialJson,
    GPUMaterialFactory::DEFAULT);
}

std::shared_ptr<GPUObject> DataService::buildObject(
    const nlohmann::json& objectJson,
    const std::unordered_map<std::string, std::shared_ptr<GPUMaterial>>& materials,
    const std::string& sceneFilePath) const {
    std::string type = objectJson.value("type", "");

    // Auto-detect MESH from file extension when type is omitted
    if (type.empty() && objectJson.contains("file") && objectJson["file"].is_string()) {
        std::string f = objectJson["file"].get<std::string>();
        if (f.size() >= 4 && f.substr(f.size() - 4) == ".obj") {
            type = "MESH";
        }
    }

    std::shared_ptr<GPUObject> object;

    if (type == "BOX" || type == "CUB") {
        auto cub = std::make_shared<GPUCub>();
        cub->make();
        object = cub;
    } else if (type == "MESH") {
        std::string rawPath = objectJson.value("file", "");
        if (rawPath.empty()) {
            return nullptr;
        }
        std::string meshPath = resolvePath(rawPath, sceneFilePath);
        auto mesh = std::make_shared<GPUMesh>(meshPath);
        mesh->make();
        object = mesh;
    } else {
        return nullptr;
    }

    std::string materialName = objectJson.value("material", "");
    auto it = materials.find(materialName);
    if (it != materials.end()) {
        object->setMaterial(it->second);
    } else {
        object->setMaterial(
            GPUMaterialFactory::getInstance().createMaterial(GPUMaterialFactory::DEFAULT));
    }

    if (objectJson.contains("transform") && objectJson["transform"].is_object()) {
        object->aplicaTG(buildObjectTransform(objectJson["transform"]));
    }

    if (objectJson.contains("texture") && objectJson["texture"].is_string()) {
        std::string texturePath = resolvePath(objectJson["texture"].get<std::string>(), sceneFilePath);
        object->initTextureGL(texturePath.c_str());
    }

    return object;
}

std::string DataService::resolvePath(const std::string& rawPath, const std::string& sceneFilePath) const {
    namespace fs = std::filesystem;

    fs::path candidate(rawPath);
    if (candidate.is_absolute() && fs::exists(candidate)) {
        return candidate.string();
    }

    fs::path scenePath(sceneFilePath);
    fs::path sceneDir = scenePath.parent_path();

    fs::path normalizedRelative = normalizeRelative(rawPath);

    fs::path fromSceneDir = (sceneDir / normalizedRelative).lexically_normal();
    if (fs::exists(fromSceneDir)) {
        return fromSceneDir.string();
    }

    fs::path fromResources = (fs::path(RESOURCES_DIR) / normalizedRelative).lexically_normal();
    if (fs::exists(fromResources)) {
        return fromResources.string();
    }

    return fromSceneDir.string();
}

glm::vec3 DataService::readVec3(const nlohmann::json& j, const char* field, const glm::vec3& fallback) const {
    if (!j.contains(field) || !j[field].is_array() || j[field].size() < 3) {
        return fallback;
    }

    return glm::vec3(
        j[field][0].get<float>(),
        j[field][1].get<float>(),
        j[field][2].get<float>());
}

glm::mat4 DataService::buildObjectTransform(const nlohmann::json& transformJson) const {
    glm::vec3 translation = readVec3(transformJson, "translation", glm::vec3(0.0f, 0.0f, 0.0f));
    glm::vec3 rotationDeg = readVec3(transformJson, "rotationDeg", glm::vec3(0.0f, 0.0f, 0.0f));
    glm::vec3 scale = readVec3(transformJson, "scale", glm::vec3(1.0f, 1.0f, 1.0f));

    glm::mat4 m(1.0f);
    m = glm::translate(m, translation);
    m = glm::rotate(m, glm::radians(rotationDeg.x), glm::vec3(1.0f, 0.0f, 0.0f));
    m = glm::rotate(m, glm::radians(rotationDeg.y), glm::vec3(0.0f, 1.0f, 0.0f));
    m = glm::rotate(m, glm::radians(rotationDeg.z), glm::vec3(0.0f, 0.0f, 1.0f));
    m = glm::scale(m, scale);

    return m;
}
