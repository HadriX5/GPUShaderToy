#include "Utilities/TestUtils.hpp"

#include <fstream>

#include <GL/glew.h>

#include "Utilities/ImageCompare.hpp"

Image TestUtils::captureCurrentRender() {
    GLint viewport[4];
    glGetIntegerv(GL_VIEWPORT, viewport);
    int width = viewport[2];
    int height = viewport[3];

    Image img(width, height, 3);
    glPixelStorei(GL_PACK_ALIGNMENT, 1);
    glReadPixels(0, 0, width, height, GL_RGB, GL_UNSIGNED_BYTE, img.getData());

    return img;
}

bool TestUtils::writeJsonToFile(const std::string& filePath, const nlohmann::json& json) {
    std::ofstream out(filePath);
    if (!out) {
        return false;
    }

    out << json.dump(2) << std::endl;
    return static_cast<bool>(out);
}

int TestUtils::processRenderedImage(const Image& rendered, const ProgramArgs& args, std::ostream& outputStream, std::ostream& errorStream) {
    if (!rendered.isValid()) {
        errorStream << "No s'ha pogut capturar el render actual\n";
        return 2;
    }

    if (!args.outFile.empty()) {
        rendered.saveImage(args.outFile.c_str());
        outputStream << "Render exportat a: " << args.outFile << std::endl;
    }

    if (!args.compareMode()) {
        return 0;
    }

    // Use a deterministic orientation for reference loading, independent of previous texture loads.
    stbi_set_flip_vertically_on_load(true);
    Image reference(args.referenceFile.c_str());
    stbi_set_flip_vertically_on_load(false);
    if (!reference.isValid()) {
        errorStream << "No s'ha pogut carregar la imatge de referencia: " << args.referenceFile << std::endl;
        return 2;
    }

    ImageDiffResult diffResult = ImageCompare::compare(reference, rendered, static_cast<std::uint8_t>(args.tolerance));

    if (!args.diffOutFile.empty()) {
        Image diffImage = ImageCompare::buildDiffImage(reference, rendered, static_cast<std::uint8_t>(args.tolerance));
        diffImage.saveImage(args.diffOutFile.c_str());
    }

    if (!args.jsonOutFile.empty()) {
        if (!writeJsonToFile(args.jsonOutFile, ImageCompare::toJson(diffResult))) {
            errorStream << "No s'ha pogut escriure el JSON de resultat: " << args.jsonOutFile << std::endl;
            return 2;
        }
    }

    outputStream << "COMPARE: equal=" << (diffResult.equal ? "true" : "false")
                 << " differentPixels=" << diffResult.differentPixels
                 << " maxAbs=" << diffResult.maxAbsChannelDiff
                 << " meanAbs=" << diffResult.meanAbsChannelDiff << std::endl;

    return diffResult.equal ? 0 : 1;
}