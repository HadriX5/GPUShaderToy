#include "Utilities/ImageCompare.hpp"

#include <algorithm>
#include <cmath>

namespace {
glm::vec3 readPixelOrZero(const Image& image, int x, int y) {
    if (!image.isValid() || x < 0 || y < 0 || x >= image.getWidth() || y >= image.getHeight()) {
        return glm::vec3(0.0f);
    }
    return image.getPixelColor(x, y);
}
}

ImageDiffResult ImageCompare::compare(const Image& reference, const Image& rendered, std::uint8_t tolerance) {
    ImageDiffResult result;
    result.widthReference = reference.getWidth();
    result.heightReference = reference.getHeight();
    result.channelsReference = reference.getChannels();
    result.widthRendered = rendered.getWidth();
    result.heightRendered = rendered.getHeight();
    result.channelsRendered = rendered.getChannels();
    result.tolerance = tolerance;

    if (!reference.isValid() || !rendered.isValid()) {
        return result;
    }

    const bool sameGeometry =
        reference.getWidth() == rendered.getWidth() &&
        reference.getHeight() == rendered.getHeight() &&
        reference.getChannels() == rendered.getChannels();

    result.totalPixels = static_cast<std::uint64_t>(std::max(reference.getWidth(), rendered.getWidth())) *
                         static_cast<std::uint64_t>(std::max(reference.getHeight(), rendered.getHeight()));

    if (!sameGeometry) {
        result.equal = false;
        result.differentPixels = result.totalPixels;
        result.maxAbsChannelDiff = 255.0f;
        result.meanAbsChannelDiff = 255.0f;
        return result;
    }

    const unsigned char* referenceData = reference.getData();
    const unsigned char* renderedData = rendered.getData();
    const int channels = reference.getChannels();
    const int pixelCount = reference.getWidth() * reference.getHeight();
    double totalChannelDiff = 0.0;

    result.totalPixels = static_cast<std::uint64_t>(pixelCount);

    for (int pixelIndex = 0; pixelIndex < pixelCount; ++pixelIndex) {
        bool pixelDifferent = false;

        for (int channelIndex = 0; channelIndex < channels; ++channelIndex) {
            const int dataIndex = pixelIndex * channels + channelIndex;
            const float channelDiff = std::abs(int(referenceData[dataIndex]) - int(renderedData[dataIndex]));

            totalChannelDiff += channelDiff;
            result.maxAbsChannelDiff = std::max(result.maxAbsChannelDiff, channelDiff);

            if (channelDiff > tolerance) {
                pixelDifferent = true;
            }
        }

        if (pixelDifferent) {
            ++result.differentPixels;
        }
    }

    const double totalChannels = static_cast<double>(pixelCount) * static_cast<double>(channels);
    result.meanAbsChannelDiff = totalChannels > 0.0 ? static_cast<float>(totalChannelDiff / totalChannels) : 0.0f;
    result.equal = result.differentPixels == 0;

    return result;
}

Image ImageCompare::buildDiffImage(const Image& reference, const Image& rendered, std::uint8_t tolerance) {
    const int diffWidth = std::max(reference.getWidth(), rendered.getWidth());
    const int diffHeight = std::max(reference.getHeight(), rendered.getHeight());
    Image diffImage(std::max(diffWidth, 1), std::max(diffHeight, 1), 3);

    for (int y = 0; y < diffImage.getHeight(); ++y) {
        for (int x = 0; x < diffImage.getWidth(); ++x) {
            const bool inReference = x < reference.getWidth() && y < reference.getHeight();
            const bool inRendered = x < rendered.getWidth() && y < rendered.getHeight();

            if (!inReference || !inRendered) {
                diffImage.setPixelColor(x, y, glm::vec3(1.0f, 0.0f, 1.0f));
                continue;
            }

            const glm::vec3 referenceColor = readPixelOrZero(reference, x, y);
            const glm::vec3 renderedColor = readPixelOrZero(rendered, x, y);
            glm::vec3 diffColor = glm::abs(referenceColor - renderedColor);

            diffColor.r = diffColor.r > (static_cast<float>(tolerance) / 255.0f) ? diffColor.r : 0.0f;
            diffColor.g = diffColor.g > (static_cast<float>(tolerance) / 255.0f) ? diffColor.g : 0.0f;
            diffColor.b = diffColor.b > (static_cast<float>(tolerance) / 255.0f) ? diffColor.b : 0.0f;

            diffImage.setPixelColor(x, y, glm::clamp(diffColor, 0.0f, 1.0f));
        }
    }

    return diffImage;
}

nlohmann::json ImageCompare::toJson(const ImageDiffResult& result) {
    return {
        {"equal", result.equal},
        {"reference", {
            {"width", result.widthReference},
            {"height", result.heightReference},
            {"channels", result.channelsReference}
        }},
        {"rendered", {
            {"width", result.widthRendered},
            {"height", result.heightRendered},
            {"channels", result.channelsRendered}
        }},
        {"differentPixels", result.differentPixels},
        {"totalPixels", result.totalPixels},
        {"maxAbsChannelDiff", result.maxAbsChannelDiff},
        {"meanAbsChannelDiff", result.meanAbsChannelDiff},
        {"tolerance", result.tolerance}
    };
}