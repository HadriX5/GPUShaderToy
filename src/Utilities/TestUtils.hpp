#pragma once

#include <iosfwd>
#include <string>

#include <nlohmann/json.hpp>

#include "Image.hpp"
#include "ProgramArgs.hpp"

class TestUtils {
public:
    static Image captureCurrentRender();
    static bool writeJsonToFile(const std::string& filePath, const nlohmann::json& json);
    static int processRenderedImage(const Image& rendered, const ProgramArgs& args, std::ostream& outputStream, std::ostream& errorStream);
};