#include <assemblyInterpreter.h>

#include <iostream>

int main(int argc, char* argv[]) {

    // e.g.  emPrep <filepath>
    if (argc != 2) {
        std::cout << "Usage: emPrep <filepath>" << std::endl;
    }

    Interpreter interpter(argv[1]);
    const auto& instructions = interpter.getInstructions();
    if (instructions.empty()) {
        std::cout << "code page has empty instruction" << std::endl; 
    }
    interpter.dumpInstructions();
    interpter.run();

    return 0;
}