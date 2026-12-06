#ifndef ASSEMBLYINTERPRETER_H
#define ASSEMBLYINTERPRETER_H

#include <iostream>
#include <instructions.h>
#include <stack>

class Interpreter {
    public:
        Interpreter(std::string fileName) : fileName_(fileName) {}

        // lazy loading?
        const Instructions& getInstructions();
        const LabelToAddress& getLabelToAddress();

        void dumpInstructions();
        void run();
    private:
        void parseInstructions(const std::string& content);

    private:
        bool loaded = false;

        Instructions instructions_; // if loaded successfully
        LabelToAddress labelToAddress_;        

        std::string fileName_;
};

#endif // ASSEMBLYINTERPRETER_H