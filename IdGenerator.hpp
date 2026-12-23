#pragma once
#include "string"

class IdGenerator{//singleton class
    private:
        int reg_counter = 0; 
        int label_counter = 0;
        int func_counter = 0;
        int cfg_mark_counter = 0;
        IdGenerator() = default;
        IdGenerator(const IdGenerator&) = delete;
        IdGenerator operator=(const IdGenerator&) = delete;
    public:
        static IdGenerator& getInstance();
        std::string next_reg();
        std::string get_reg_n();
        std::string next_label();
        std::string get_label_n();
        std::string next_func();
        std::string get_func_n();

        std::string get_cfg_mark();
        std::string next_cfg_mark();
};