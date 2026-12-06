#include <assemblyInterpreter.h>
#include <fstream> // ifstream
#include <sstream> // ostringstream, istringstream
#include <string> // getline
#include <optional>
#include <variant>

namespace {
    std::string readFile(const std::string& filePath) {
        std::ifstream file(filePath);
        if (!file.is_open()) {
            throw std::runtime_error("bad filePath");
        }
        std::ostringstream ss;
        ss << file.rdbuf();
        return ss.str();
    }

    std::optional<std::variant<Instruction, Label>> processLine(const std::string& line) {
        std::istringstream inputStream(line);
        // parse tokens for each line
        std::string token;
        if (! (inputStream >> token)) {
            return std::nullopt; // blank line
        }
        if (token.back() == ':') {
            // it's a label
            std::string labelName = token.substr(0, token.size() - 1);
            return std::optional<Label>(Label{labelName});
        }
        // probably real instructions, check opcode
        Instruction instr;
        // build enum field
        instr.opCode = (token == "PUSH") ? PUSH :
                       (token == "ADD") ? ADD :
                       (token == "SUB") ? SUB :
                       (token == "MUL") ? MUL :  // 0 operand, pop 2 from stack, push result
                       (token == "DIV") ? DIV :
                       (token == "PRINT") ? PRINT :
                       (token == "POP") ? POP :
                       (token == "DUP") ? DUP :
                       (token == "SWAP") ? SWAP :
                       (token == "JMP") ? JMP :
                       (token == "JZ") ? JZ :
                       (token == "HALT") ? HALT : HALT;
        if (token == "PUSH") {
            instr.opCode = PUSH;
            if (inputStream >> token) {
                instr.operands.push_back({IMMEDIATE, token});
            } else {
                throw std::runtime_error("PUSH needs 1 operand");
            }
        } else if (token == "JMP" ||  token == "JZ") {
            if (inputStream >> token) {
                instr.operands.push_back({LABEL, token});
            } else {
                throw std::runtime_error("JMP or JZ needs 1 operand");
            }
        }
        return std::optional<Instruction>(instr);
    }

}; // unnamed

// stream file content into data store
void Interpreter::parseInstructions(const std::string& content)
{
    std::istringstream inputStream(content);

    std::string line;
    Instruction instruction; // one instruct per line
    while (std::getline(inputStream, line)) {
        auto parsed = processLine(line);
        if (!parsed) { // if variant is nullopt, empty token
            continue; // next line
        }
        // variant's got a value
        if (std::get_if<Instruction>(&parsed.value()))
        {
            auto inst = std::get<Instruction>(parsed.value());
            instructions_.push_back(inst);
        } else {
            auto label = std::get<Label>(parsed.value());
            labelToAddress_[label.name] = instructions_.size();
        }
    }    
}


const Instructions& Interpreter::getInstructions() {
    if (!loaded) {
        parseInstructions(readFile(fileName_));
        loaded = true;
    }

    return instructions_;
}

const LabelToAddress& Interpreter::getLabelToAddress()
{
    if (!loaded) {
        parseInstructions(readFile(fileName_));
        loaded = true;
    }
    return labelToAddress_;
}

void Interpreter::dumpInstructions()
{
    std::cout << "Instructions" << std::endl;
    size_t pc = 0;
    for (auto i : instructions_) {
        std::cout << "  [" << pc++ << "] ";
        switch (i.opCode) {
            case PUSH: std::cout << "PUSH"; break;
            case ADD: std::cout << "ADD"; break;
            case SUB: std::cout << "SUB"; break;
            case MUL: std::cout << "MUL"; break;
            case DIV: std::cout << "DIV"; break;
            case PRINT: std::cout << "PRINT"; break;
            case POP: std::cout << "POP"; break;
            case DUP: std::cout << "DUP"; break;
            case SWAP: std::cout << "SWAP"; break;
            case JMP: std::cout << "JMP"; break;
            case JZ: std::cout << "JZ"; break;
            case HALT: std::cout << "HALT"; break;
        }
        for (auto operand : i.operands) {
            std::cout << " " << operand.value;
        }
        std::cout << std::endl;
    }
    std::cout << "Labels to Address" << std::endl;
    for (auto l : labelToAddress_) {
        std::cout << "  " << l.first << " maps to [" << l.second << "]" << std::endl;
    }
}

void Interpreter::run()
{
    std::cout << "Running: " << std::endl;
    std::stack<int> stack;
    size_t programCounter = 0;
    bool halted = false;

    while (!halted && programCounter < instructions_.size())
    {
        bool jumped = false;
        auto instr = instructions_[programCounter];

        std::cout << "  instruction: " << programCounter << std::endl;

        switch (instr.opCode) {
            case PUSH:
                {
                    // size and operandType check check if you want.
                    int value = atoi(instr.operands[0].value.c_str());
                    stack.push(value);
                }
                break;
            case ADD:
            case SUB:
            case MUL:
            case DIV:
                {
                    int right = stack.top(); stack.pop();
                    int left = stack.top(); stack.pop();
                    int result = 0;
                    if (instr.opCode == ADD) {
                        result = left + right;
                    } else if (instr.opCode == SUB) {
                        result = left - right;
                    } else if (instr.opCode == MUL) {
                        result = left * right;
                    } else if (instr.opCode == DIV) {
                        result = left / right;
                    }
                    stack.push(result);
                }
                break;
            case PRINT:
                {
                    int top = stack.top(); stack.pop();
                    std::cout << top << std::endl;
                }
                break;
            case POP:
                stack.pop();
                break;
            case DUP:
                {
                    int topVal = stack.top();
                    stack.push(topVal);
                }
                break;
            case SWAP:
                {
                    int firstVal = stack.top(); stack.pop();
                    int secondVal = stack.top(); stack.pop();
                    stack.push(firstVal);
                    stack.push(secondVal);
                }
                break;
            case JMP:
                {
                    std::string label = instr.operands[0].value;
                    size_t nextPC = labelToAddress_[label];
                    std::cout << "[" << label << "] jumps to nextPC: " << nextPC << std::endl;
                    programCounter = nextPC;
                    jumped = true;
                }
                break;
            case JZ:
                {
                    int top = stack.top(); stack.pop();
                    if (top==0) {
                        // check number of operands, or operand types
                        std::string label = instr.operands[0].value;
                        size_t nextPC = labelToAddress_[label];
                        std::cout << "[" << label << "] jumps to nextPC: " << nextPC << std::endl;
                        programCounter = nextPC;
                        jumped = true;
                    }
                }
                break;
            case HALT:
                halted = true;
                break;
        };

        if (!jumped) {
            programCounter++;
        }
    }
}
