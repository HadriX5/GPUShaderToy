#pragma once

#include <iosfwd>
#include <string>

class ProgramArgs {
public:
    std::string executableName;
    std::string startupSceneFile;
    std::string outFile;
    std::string referenceFile;
    std::string diffOutFile;
    std::string jsonOutFile;
    bool withGUI = false;
    int tolerance = 0;
    bool showHelp = false;

    static bool parse(int argc, char* argv[], ProgramArgs& args, std::ostream& errorStream);
    static void printHelp(const char* executable, std::ostream& outputStream);

    bool compareMode() const { return !referenceFile.empty(); }
};