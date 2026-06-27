#include "Utilities/ProgramArgs.hpp"

#include <exception>
#include <iostream>

bool ProgramArgs::parse(int argc, char* argv[], ProgramArgs& args, std::ostream& errorStream) {
    args.executableName = argc > 0 ? argv[0] : "P2-GPUShaderToy";

    for (int i = 1; i < argc; ++i) {
        std::string arg = argv[i];
        if (arg == "--help" || arg == "-h") {
            args.showHelp = true;
            return true;
        } else if (arg == "--scene" && i + 1 < argc) {
            args.startupSceneFile = argv[++i];
        } else if (arg == "--out" && i + 1 < argc) {
            args.outFile = argv[++i];
        } else if (arg == "--reference" && i + 1 < argc) {
            args.referenceFile = argv[++i];
        } else if (arg == "--diff-out" && i + 1 < argc) {
            args.diffOutFile = argv[++i];
        } else if (arg == "--json-out" && i + 1 < argc) {
            args.jsonOutFile = argv[++i];
        } else if (arg == "--tolerance" && i + 1 < argc) {
            try {
                args.tolerance = std::stoi(argv[++i]);
            } catch (const std::exception&) {
                errorStream << "Valor invalid per --tolerance\n";
                return false;
            }
            if (args.tolerance < 0 || args.tolerance > 255) {
                errorStream << "--tolerance ha d'estar entre 0 i 255\n";
                return false;
            }
        } else if (arg == "--with-gui") {
            args.withGUI = true;
        } else {
            errorStream << "Argument desconegut o incomplet: " << arg << "\n";
            return false;
        }
    }

    if (!args.compareMode() && (!args.diffOutFile.empty() || !args.jsonOutFile.empty() || args.tolerance != 0)) {
        errorStream << "--diff-out, --json-out i --tolerance requereixen --reference\n";
        return false;
    }

    if (args.compareMode() && args.withGUI) {
        errorStream << "El mode de comparacio es fa sempre sense GUI. No es pot combinar amb --with-gui\n";
        return false;
    }

    return true;
}

void ProgramArgs::printHelp(const char* executable, std::ostream& outputStream) {
    outputStream << "Usage: " << executable << " [options]\n"
                 << "  --help, -h              Mostra aquesta ajuda\n"
                 << "  --scene <file>          Carrega una escena al iniciar\n"
                 << "  --out <file>            Guarda el render generat\n"
                 << "  --with-gui              Guarda el render amb GUI composada\n"
                 << "  --reference <file>      Compara el render sense GUI amb una imatge de referencia\n"
                 << "  --diff-out <file>       Guarda una imatge amb les diferencies\n"
                 << "  --json-out <file>       Guarda un JSON amb el resultat de la comparacio\n"
                 << "  --tolerance <0..255>    Tolerancia maxima per canal en la comparacio\n";
}