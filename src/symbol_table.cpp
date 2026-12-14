#include "symbol_table.h"

void SymbolTable::insert_new(segment seg) {
    switch (seg) {
        case segment::ARGUMENT:
            table.push_back({seg, "argument", (++it) -> keyword, (++it) -> keyword, argument_index++});
            break;
        case segment::LOCAL:
            table.push_back({seg, "local", (++it) -> keyword, (++it) -> keyword, local_index++});
            break;
        case segment::THIS:
            table.push_back({seg, "this", (++it) -> keyword, (++it) -> keyword, this_index++});
            break;
        case segment::THAT:
            table.push_back({seg, "that", (++it) -> keyword, (++it) -> keyword, that_index++});
            break;
        case segment::STATIC:
            table.push_back({seg, "static", (++it) -> keyword, (++it) -> keyword, static_index++});
            break;
    }
    ++it;
}

void SymbolTable::insert_copy() {
    TableRow last_row = table.back();
    ++last_row.index; 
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
