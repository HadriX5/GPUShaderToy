#pragma once

#include <cstdint>

#include <nlohmann/json.hpp>

#include "Image.hpp"

struct ImageDiffResult {
    bool equal = false;
    int widthReference = 0;
    int heightReference = 0;
    int channelsReference = 0;
    int widthRendered = 0;
    int heightRendered = 0;
    int channelsRendered = 0;
    std::uint64_t differentPixels = 0;
    std::uint64_t totalPixels = 0;
    float maxAbsChannelDiff = 0.0f;
    float meanAbsChannelDiff = 0.0f;
    std::uint8_t tolerance = 0;
};

class ImageCompare {
public:
    static ImageDiffResult compare(const Image& reference, const Image& rendered, std::uint8_t tolerance = 0);
    static Image buildDiffImage(const Image& reference, const Image& rendered, std::uint8_t tolerance = 0);
    static nlohmann::json toJson(const ImageDiffResult& result);
};