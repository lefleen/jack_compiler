#pragma once

#include <string>
#include <algorithm>
#include <cstdint>
#include <string_view>
#include <vector>

#include "header.h"

enum class segment : std::uint8_t {
    ARGUMENT, 
    LOCAL, 
    THIS,
    THAT,
    STATIC,
    TEMP
};

class SymbolTable {
    struct TableRow {
        segment seg;
        std::string str_seg = "";
        std::string_view var_type = "";
        std::string_view var_name = "";
        size_t index = 0;
    };

    std::vector<TableRow> table;

    size_t argument_index = 0;
    size_t local_index = 0;
    size_t this_index = 0;
    size_t that_index = 0;
    size_t static_index = 0;
    size_t temp_index = 0;
public:
    void insert_new(segment seg, std::string_view var_type, std::string_view var_name);

    void insert_copy(std::string_view var_name);

    size_t get_index(segment seg) const noexcept;

    std::string get_segment(std::string_view var_name) const noexcept;

    std::string get_type(std::string_view var_name) const noexcept;

    void reset() noexcept;

    SymbolTable() = default;

    SymbolTable(const SymbolTable& other) = delete;
};
