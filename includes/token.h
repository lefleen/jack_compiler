#pragma once

#include <string>
#include <vector>
#include <algorithm>
#include <string_view>
#include <array>

#include "header.h"

constexpr std::array<bool, 256> build_symbols_table() {
    std::array<bool, 256> table {};

    for(char c : "+-*/=(){}[];,.<>&|~") {
        table[static_cast<unsigned char>(c)] = true;
    }

    return table;
}

constexpr std::array<token_table, QUANTITY_KEYWORDS> build_token_enum_table() {
    std::array<token_table, QUANTITY_KEYWORDS> table{};

    table[0] = {"class", enum_type_token::CLASS};
    table[1] = {"constructor", enum_type_token::CONSTRUCTOR};
    table[2] = {"function", enum_type_token::FUNCTION};
    table[3] = {"method", enum_type_token::METHOD};
    table[4] = {"field", enum_type_token::FIELD};
    table[5] = {"static", enum_type_token::STATIC};
    table[6] = {"var", enum_type_token::VAR};
    table[7] = {"true", enum_type_token::TRUE};
    table[8] = {"false", enum_type_token::FALSE};
    table[9] = {"this", enum_type_token::THIS};
    table[10] = {"let", enum_type_token::LET};
    table[11] = {"do", enum_type_token::DO};
    table[12] = {"if", enum_type_token::IF};
    table[13] = {"else", enum_type_token::ELSE};
    table[14] = {"while", enum_type_token::WHILE};
    table[15] = {"return", enum_type_token::RETURN};
    table[16] = {"int", enum_type_token::INT};
    table[17] = {"char", enum_type_token::CHAR};
    table[18] = {"boolean", enum_type_token::BOOLEAN};
    table[19] = {"void", enum_type_token::VOID};
    table[20] = {"null", enum_type_token::NULL_};

    std::sort(table.begin(), table.end(), [](token_table a, token_table b) {
        return a.keyword < b.keyword;
    });

    return table;
}

class Token{
    std::string text_programm = "";
    size_t index_cur_token = 0;

    bool has_more_tokens() const;

    std::string_view get_next_token();

    enum_type_token get_type_token(std::string_view token);

    enum_type_token get_enum_keyword(std::string_view token) const;

    void delete_one_line_comments();

    void delete_many_lines_comments();

    static constexpr std::array<bool, 256> symbols =  build_symbols_table();
    static constexpr std::array<token_table, QUANTITY_KEYWORDS> token_enum_table = build_token_enum_table();


public:
    void get_token_table(std::vector<token_table>& token_table_);

    Token(std::string&& text_programm) : text_programm(std::move(text_programm)) {}
    Token(const std::string& text_programm) : text_programm(text_programm) {}
};
