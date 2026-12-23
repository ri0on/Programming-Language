#include "IdGenerator.hpp"


IdGenerator& IdGenerator::getInstance(){
    static IdGenerator instance;
    return instance;
}

std::string IdGenerator::next_reg(){
    return std::to_string(++reg_counter);
}

std::string IdGenerator::next_label(){
    return std::to_string(++label_counter);
}

std::string IdGenerator::get_reg_n(){
    return std::to_string(reg_counter);
}

std::string IdGenerator::get_label_n(){
    return std::to_string(label_counter);
}

std::string IdGenerator::next_func(){
    return std::to_string(++func_counter);
};
std::string IdGenerator::get_func_n(){
    return std::to_string(func_counter);
};

std::string IdGenerator::get_cfg_mark(){
    return "M:" + std::to_string(cfg_mark_counter) + "\n";
}

std::string IdGenerator::next_cfg_mark(){
    return "M:" + std::to_string(++cfg_mark_counter) + "\n";
}