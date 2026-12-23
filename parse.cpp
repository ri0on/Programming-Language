#include "parse.hpp"
#include "IdGenerator.hpp"
#include <iostream>
#include <stdexcept>



CFG* Parse::IF_statement(CFG* cfg, block& steps){
    AST ast = cfg->getAST();
    bool trueReturns = false;
    IdGenerator& counter = IdGenerator::getInstance();
    std::string num = counter.get_label_n();
    counter.next_label();
    IdGenerator& mark = IdGenerator::getInstance();
    std::string rg_cond = genExpression(ast.children[0], steps);
    steps.push_back("jne .else_block" + num + "\n");
    CFG* tr = cfg->link;//cfg->tru e
    
    while(tr != nullptr && tr->getType() != MERGE && tr->getType() != RETURN){
        cfg_mark[tr] = mark.get_cfg_mark(); 
        CFG* tmp = Fill_block(tr, steps);
        if(tmp != nullptr){
            tr = tmp->link;
        }else{
            if(tr->getType() == IF){
                trueReturns = true;
                break;
            }
                
            tr=tr->link;
        }
    }

    if(tr != nullptr && tr->getType() == RETURN){
        Fill_block(tr, steps);
        trueReturns = true;
    }
    if(!trueReturns){
        steps.push_back("jmp .end_if" + num + "\n");
    }

    steps.push_back(".else_block" + num + ":" + "\n" );
    CFG* fl = cfg->sec_link;//cfg->false
    bool falseReturns = false;
    while(fl != nullptr && fl->getType() != MERGE && fl->getType() != RETURN){
        cfg_mark[fl] = mark.get_cfg_mark(); 
        CFG* tmp = Fill_block(fl, steps);
        if(tmp != nullptr){
            fl = tmp->link;
        }else{
            if(fl->getType() == IF){
                falseReturns = true;
                break;
            }
            
            fl=fl->link;
        }
    }

    if(fl != nullptr && fl->getType() == RETURN){
        Fill_block(fl, steps);
        falseReturns = true;
    }

    steps.push_back(".end_if" + num + ":" + "\n" );
    if(trueReturns && falseReturns){
        return nullptr;
    }
    else if(trueReturns){
        return fl;
    }
    else{
        return tr;
    }
}

CFG* Parse::WHILE_statement(CFG* cfg, block& steps){
    AST ast = cfg->getAST();
    IdGenerator& counter = IdGenerator::getInstance();
    std::string num = counter.get_label_n();
    counter.next_label();
    IdGenerator& mark = IdGenerator::getInstance();
    steps.push_back(".while_block" + num + ":" + "\n" );
    std::string rg_cond = genExpression(ast.children[0], steps);
    steps.push_back("jne .while_end" + num + "\n");
    bool interRetFlag = false;
    CFG* wh_body = cfg->link;
    while(wh_body != nullptr && wh_body != cfg){
        cfg_mark[wh_body] = mark.get_cfg_mark(); 
        CFG* tmp = Fill_block(wh_body, steps);
        if(tmp != nullptr){
            wh_body = tmp;
        } else if(wh_body->getType() == IF){
            interRetFlag = true;
            break;
        }  
        wh_body = wh_body->link;
    }
    if(wh_body == nullptr) {interRetFlag = true;}
    if(!interRetFlag){
        steps.push_back("jmp .while_block" + num + "\n");
    }
    
    steps.push_back(".while_end" + num + ":" + "\n" );
    return cfg->sec_link;
}

CFG* Parse::FUNC_statement(CFG* cfg, block& steps){
    IdGenerator& counter = IdGenerator::getInstance();
    counter.next_label();
    AST ast = cfg->getAST();
    steps.push_back("." + ast.getValue() + ":" + "\n");
    CFG* it = cfg;
    while(it->link != nullptr && it->link->getType() == PARAM){
        genExpression(it->link->getAST(), steps);
        it = it->link;
    }
    return it;
}

std::unordered_map<CFG*, std::string> Parse::cfg_mark;
std::map<std::string, std::string> Parse::regs;

std::string Parse::regInc(){
    IdGenerator& counter = IdGenerator::getInstance();
    return counter.next_reg();
}
std::string Parse::mapReg(std::string op){
    if(Parse::regs.find(op) == Parse::regs.end()){
        Parse::regs[op] = "r" + regInc();
        return Parse::regs[op];
        
    } else{
        return Parse::regs[op];
    }
}

CFG* Parse::Fill_block(CFG* cfg, block& steps){
    AST ast = cfg->getAST();
    CFG* cfg_out = nullptr;
    switch(cfg->getType()){
   
        case VAR: {
            std::string rg1 = mapReg(ast.getValue());
            std::string rg2 = genExpression(ast.children[0], steps);
            steps.push_back("move "+rg1+","+rg2);
            cfg_out = nullptr;
            break;
        }
        case RETURN:{
            std::string rg1 = genExpression(ast.children[0], steps);
            steps.push_back("move rax, " + rg1);
            steps.push_back("ret");
            cfg_out = nullptr;
            break;
        }
        case IF:{
            cfg_out = IF_statement(cfg, steps);
            break;
        }
        case WHILE:{
            cfg_out = WHILE_statement(cfg, steps);
            break;
        }
        case FUNC:{
            cfg_out = FUNC_statement(cfg, steps);
            break;
        }
        default:{
            genExpression(ast, steps);
            break;
        }
    }
    return cfg_out;
}

//map<var,reg>

Parse::Parse(std::vector<CFG*>& funcs, std::ofstream& output){
    for(auto& func : funcs){
        std::map<std::string, std::string> old_regs = regs;
        regs.clear();
        to_assemble(func, output);
        regs = old_regs;
    }
}
// бежим по функциям, опускаемся в них глубже
void Parse::to_assemble(CFG* cfg_el, std::ofstream& output){
    block b;
    IdGenerator& mark = IdGenerator::getInstance();
    CFG* it = Fill_block(cfg_el, b);
    while(it->link != nullptr){//nullptr ли? ведь последняя вершина это return а это не nullptr
        if(it->link->getType() == MERGE){
            it = it->link;
            continue;
        }
        if(!cfg_mark.contains(it->link)){//проверяем если мы уже обробатывали эту вершину, ведь у нас могут быть циклы.
            CFG* tmp = Fill_block(it->link, b);
            
            cfg_mark[it->link] = mark.get_cfg_mark();//принимать 
            if(it->link->getType() == IF && tmp == nullptr) break;
            if(tmp == nullptr) {
                it = it->link;
                
            } else{
                it = tmp;
            }
        } else{
            it = it->link;
        }
        // if(it->sec_link == nullptr){
        //     if(!cfg_mark.contains(it->link)){
        //         Fill_block(it->link, b);
        //         cfg_mark[it->link] = mark.get_cfg_mark(); 
        //     }
        // }
    }
    for(auto& str : b){
        output << str << "\n";        
    }
}

std::string Parse::genExpression(AST expr, block& steps){
  
    switch (expr.getType()){
            case LIT:{return expr.getValue();}
            case VAR_REF:{
                return mapReg(expr.getValue());
            }
            case SUM:{
                std::string left = genExpression(expr.children[0], steps);
                std::string right = genExpression(expr.children[1], steps);
                std::string rg = "rg" + regInc();
                steps.push_back("add " + rg + ", " + left + ", " + right);
                return rg;
            }
            case ASSIGN:{
                std::string left = genExpression(expr.children[0], steps);
                std::string right = genExpression(expr.children[1], steps);
                steps.push_back("move " + left + ", " + right);
                return left;
            }
            case SUB:{
                std::string left = genExpression(expr.children[0], steps);
                std::string right = genExpression(expr.children[1], steps);
                std::string rg = "rg" + regInc();
                steps.push_back("sub " + rg + ", " + left + ", " + right);
                return rg;
            }
            case MUL:{
                std::string left = genExpression(expr.children[0], steps);
                std::string right = genExpression(expr.children[1], steps);
                std::string rg = "rg" + regInc();
                steps.push_back("mul " + rg + ", " + left + ", " + right);
                return rg;
            }
            case PARAM:{//счетчик параметров
                std::string name = expr.getValue();
                std::string rg = mapReg(name);
                steps.push_back("move " + rg + ", " + "param");
                return rg;
            }
            case DIV:{
                std::string left = genExpression(expr.children[0], steps);
                std::string right = genExpression(expr.children[1], steps);
                std::string rg = "rg" + regInc();
                steps.push_back("div " + rg + ", " + left + ", " + right);
                return rg;
            }
            case LESS:{
                std::string left = genExpression(expr.children[0], steps);
                std::string right = genExpression(expr.children[1], steps);
                std::string rg = "rg" + regInc();
                steps.push_back("less " + rg + ", " + left + ", " + right);
                return rg;
            }
            case MORE:{
                std::string left = genExpression(expr.children[0], steps);
                std::string right = genExpression(expr.children[1], steps);
                std::string rg = "rg" + regInc();
                steps.push_back("more " + rg + ", " + left + ", " + right);
                return rg;
            }
            case CMP:{
                std::string left = genExpression(expr.children[0], steps);
                std::string right = genExpression(expr.children[1], steps);
                std::string rg = "rg" + regInc();
                steps.push_back("cmp " + rg + ", " + left + ", " + right);
                return rg;
            }
            default:{
                throw std::runtime_error("incorrect expression in PARSE.");
                break;
            }
            
        }
 
}
