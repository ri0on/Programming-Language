#pragma once
#include "CFG.hpp"
#include <fstream>
#include <map>
#include <unordered_map>

class Parse{

    private:

    // struct instr{
    //     enum instr_type type;
    //     std::vector<std::string> operands;
    // };
    typedef std::vector<std::string> block;
    std::string genExpression(AST expr, block& steps);
    static std::map<std::string, std::string> regs;
    static std::string regInc();
    static std::string mapReg(std::string op);

    static std::unordered_map<CFG*, std::string> cfg_mark;


    CFG* IF_statement(CFG* cfg, block& steps);
    CFG* WHILE_statement(CFG* cfg, block& steps);
    CFG* FUNC_statement(CFG* cfg, block& steps);

    CFG* Fill_block(CFG* cfg, block& steps);

    public:
    Parse();
    Parse(std::vector<CFG*>& funcs, std::ofstream& output);
    void to_assemble(CFG* c, std::ofstream& output);
    
};