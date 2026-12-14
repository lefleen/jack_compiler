#pragma once

#include <string_view>
#include <string>
#include <vector>
#include <iostream>

#include "symbol_table.h"
#include "header.h"

class Compile {
    std::vector<token_table>::const_iterator it;

    std::string output_code = "";
    std::string class_name = "";
    const std::string file_name = "";

    size_t index_label = 1;

    SymbolTable func_table;
    SymbolTable class_table;

    void compile_class_var_dec();

    void compile_subroutine_dec_and_body();

    void compile_parameter_list();

    void compile_var_dec();

    void compile_statements();

    void compile_let_statement();

    void compile_if_statement();

    void compile_while_statement();

    void compile_return_statement();

    void compile_do_statement();

    void compile_expression();

    void compile_term();

    void compile_expression_list(size_t& num_args);

    bool is_unary_op() const noexcept;

    bool is_binary_op() const noexcept;

    bool is_symb(const char c) const noexcept;

    bool is_next_symb(const char c) const noexcept;

    void compile_subroutine_call();

    void insert_op(std::string_view op, bool is_unary_op = false);
public:
    void compile_class();

    std::string get() const noexcept {
        return output_code;
    }

    explicit Compile(const std::vector<token_table>::const_iterator& it, const std::string& file_name) : it(it), file_name(file_name), func_table(this -> it), class_table(this -> it) {}
    Compile() = delete;
    Compile(const Compile& other) = delete;
};
