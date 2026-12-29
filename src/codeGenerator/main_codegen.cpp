#include <fstream>
#include <iostream>

#include <CliArgs.hpp>
#include <CodeGen.hpp>


int main(int argc, char* argv[]) {
    auto temp = parseCliArgs(argc, argv, "-o", "llvm_out", "ast.json");
    if (!temp) { return -300; }
    CliArgs args = temp.value();

    auto ast = CodeGen::loadAstFromJson(args.inputPath);
    if (!ast) {
        std::cerr << "Failed to load AST from file: " << args.inputPath << "\n";
        return -301;
    }

    CodeGen codegen(args.grammar);
    std::string ir = codegen.generate(*ast);
    if (codegen.hasError()) {
        return -303;
    }

    if (!args.outputPath.empty()) {
        std::ofstream outFile(args.outputPath);
        if (!outFile.is_open()) {
            std::cerr << "Failed to open output file: " << args.outputPath << "\n";
            return -302;
        }
        outFile << ir;
    } else {
        std::cout << ir;
    }

    return 0;
}