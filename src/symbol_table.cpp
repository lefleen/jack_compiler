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
        case segment::TEMP:
            index = temp_index++;
            str_seg = "temp";
            break;
    }

    table.push_back({seg, str_seg, var_type, var_name, index});
}

void SymbolTable::insert_copy(std::string_view var_name) {
    size_t index = 0;
    TableRow last_row = table.back();

    segment seg = last_row.seg;
    switch (seg) {
        case segment::ARGUMENT:
            index = argument_index++;
            break;
        case segment::LOCAL:
            index = local_index++;
            break;
        case segment::THIS:
            index = this_index++;
            break;
        case segment::THAT:
            index = that_index++;
            break;                                  
        case segment::STATIC:                       
            index = static_index++;                 
            break;                                  
        case segment::TEMP:
            index = temp_index++;
            break;
    }        

    ++last_row.index;
    last_row.var_name = var_name;
    table.push_back(last_row);
}

size_t SymbolTable::get_index(segment seg) const noexcept {
    size_t index = 0;

    switch(seg) {
        case segment::ARGUMENT:
            index = argument_index;
            break;
        case segment::LOCAL:
            index = local_index;
            break;
        case segment::THIS:
            index = this_index;
            break;
        case segment::THAT:
            index = that_index;
            break;
        case segment::STATIC:
            index = static_index;
            break;
    }

    if(index <= 0) {
        return 0;
    }
    else {
        return index - 1;
    }
}

std::string SymbolTable::get_segment(std::string_view var_name) const noexcept {
    auto it = std::find_if(table.begin(), table.end(), [var_name](const TableRow& row){return row.var_name == var_name;});

    std::string str_var_type = "";

    if(it != table.end()) {
        return (it -> str_seg + " " + std::to_string(it -> index));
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

void SymbolTable::reset() noexcept {
    argument_index = 0;
    local_index = 0;
    this_index = 0;
    that_index = 0;
    static_index = 0;

    table.clear();
}
