#pragma once

#include <string_view>
#include <string>
#include <vector>
#include <iostream>

#include "header.h"

class Compile {
    std::vector<token_table>::const_iterator it;
    std::string output_code = "";

    void compile_class_var_dec();

    void compile_static();

    void compile_field();

    void compile_subroutine_dec();

    void compile_subroutine_body();

    void compile_function();

    void compile_method();

    void compile_constructor();

    void compile_parameter_list();

    void compile_var_dec();

    void compile_statements();

    void compile_let_statement();

    void compile_if_statement();

    void compile_while_statement();

    void compile_return_statement();

    void compile_do_statement();

    void compile_else_statement();

    void compile_expression();

    void compile_term();

    void compile_expression_list();

    void write_open_token(const std::string_view str);

    void write_close_token(const std::string_view str);

    void write_token(const enum_type_token type_token);

    bool is_unary_op() const noexcept;

    bool is_binary_op() const noexcept;

    void compile_int();

    void compile_char();

    void compile_boolean();

    void compile_void();

    void compile_user_type();

    void compile_type();

    bool is_symb(const char c) const noexcept;

    bool is_next_symb(const char c) const noexcept;

    void compile_round_brackets();

    void compile_square_brackets();

    void compile_braces();

    void compile_subroutine_call();

    size_t deep_tab = 0;
public:
    void compile_class();

    std::string get() const noexcept {
        return output_code;
    }

    Compile(const std::vector<token_table>::const_iterator& it) : it(it) {}
};
