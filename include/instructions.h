#include <vector>
#include <string>
#include <unordered_map>

struct Label {
    std::string name;
};

// for labels to redirect to the next Program Counter
using LabelToAddress = std::unordered_map<std::string, unsigned int>;

// e.g. MOV 123      JMP 
enum OperandType {
    IMMEDIATE,
    LABEL,
    REGISTER   // 
};

enum OpCode {
    PUSH, // 1 operand, push to stack
    ADD,  // 0 operand, pop 2 from stack, push result
    SUB,  // 0 operand, pop 2 from stack, push result
    MUL,  // 0 operand, pop 2 from stack, push result
    DIV,  // 0 operand, pop 2 from stack, push result
    PRINT,// 0 operand, pop 1 from stack, print it
    POP,  // 0 operand, pop 1 from stack
    DUP,  // 0 operand, duplicate top of stack
    SWAP, // 0 operands: exchange the top two stack values
    JMP,  // 1 operand, jump to label
    JZ,   // 1 operand, jump to label if top of stack is zero
    HALT  // 0 operand, stop execution
};

// 
struct Operand {
    OperandType type;
    std::string value;
};

// an instruction may have 0 operand...
struct Instruction {
    OpCode opCode;
    std::vector<Operand> operands;
};

// typedef
using Instructions = std::vector<Instruction>;
