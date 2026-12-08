#pragma once 

#include <string_view>
#include <cstdint>

constexpr int QUANTITY_KEYWORDS = 32;

enum class enum_type_token : std::uint8_t {
    CLASS, 
    STATIC, 
    FIELD,
    CONSTRUCTOR,
    FUNCTION,
    METHOD,
    VAR,
    LET,
    IF,
    DO,
    ELSE,
    WHILE,
    RETURN, 
    INT, 
    CHAR, 
    BOOLEAN,
    VOID,
    TRUE,
    FALSE,
    NULL_,
    THIS,
    STRING_CONST,
    SYMBOL,
    INT_CONST,
    IDENTIFIER,
    KEYWORD,
    LT,
    GT,
    QUOT,
    AMP,
    ERR_NO_FIND_TOKEN,
    ERR_EMPTY_STR
};

struct token_table {
    std::string_view keyword;
    enum_type_token type_token;
};
