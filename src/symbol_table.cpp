#include "symbol_table.h"
#include <iostream>
void SymbolTable::insert_new(segment seg, std::string_view var_type, std::string_view var_name) {
    size_t index = 0;
    std::string str_seg = "";
    switch (seg) {
        case segment::ARGUMENT:
            index = argument_index++;
            str_seg = "argument";
            break;
        case segment::LOCAL:
            index = local_index++;
            str_seg = "local";
            break;
        case segment::THIS:
            index = this_index++;
            str_seg = "this";
            break;
        case segment::THAT:
            index = that_index++;
            str_seg = "that";
            break;
        case segment::STATIC:
            index = static_index++;
            str_seg = "static";
            break;
    }
    table.push_back({seg, str_seg, var_type, var_name, index});
}

void SymbolTable::insert_copy(std::string_view var_name) {
    TableRow last_row = table.back();
    ++last_row.index; 
    last_row.var_name = var_name;
    table.push_back(last_row);
}

size_t SymbolTable::get_index(segment seg) const noexcept {
    switch(seg) {
        case segment::ARGUMENT:
            return argument_index;
        case segment::LOCAL:
            return local_index;
        case segment::THIS:
            return this_index;
        case segment::THAT:
            return that_index;
        case segment::STATIC:
            return static_index;
    }

    return 0;
}

std::string SymbolTable::get_segment(std::string_view var_name) const noexcept {
    auto it = std::find_if(table.begin(), table.end(), [var_name](const TableRow& row){return row.var_name == var_name;});

    std::string str_var_type = "";

    if(it != table.end()) {
        return (it -> str_seg + std::to_string(it -> index));
    }

    return "";
}

std::string SymbolTable::get_type(std::string_view var_name) const noexcept {
    auto it = std::find_if(table.begin(), table.end(), [var_name](const TableRow& row){return row.var_name == var_name;});

    if(it != table.end()) {
        return std::string(it -> var_type.data(), it -> var_type.size());
    }
    
    return "";
}
