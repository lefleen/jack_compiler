#include "compile.h"

void Compile::compile_class() {
}

void Compile::compile_class_var_dec() {
}

void Compile::compile_subroutine_dec_and_body() {
}

void Compile::compile_parameter_list() {
}

void Compile::compile_var_dec() {
}

void Compile::compile_statements() {
    bool is_statement = true;
    while(is_statement) {
        switch(it -> type_token) {
            case enum_type_token::LET:
                compile_let_statement();
                break;
            case enum_type_token::IF:
                compile_if_statement();
                break;
            case enum_type_token::WHILE:
                compile_while_statement();
                break;
            case enum_type_token::RETURN:
                compile_return_statement();
                break;
            case enum_type_token::DO:
                compile_do_statement();
                break;
            default:
                is_statement = false;
        }
    }
}

void Compile::compile_let_statement() {
}

void Compile::compile_if_statement() {
}

void Compile::compile_while_statement() {
}

void Compile::compile_do_statement() {
}

void Compile::compile_return_statement() {
}

void Compile::compile_expression() {
}

void Compile::compile_term() {
    write_open_token("term");
    switch(it -> type_token) {
        case enum_type_token::INT_CONST:
            break;
        case enum_type_token::STRING_CONST:
            break;
        case enum_type_token::SYMBOL:
            if(is_unary_op()) {
                compile_term();
                break;
            }
            else if(is_symb('(')) {
                break;
            }
            break;
        case enum_type_token::IDENTIFIER:
            if(is_next_symb('[')) {
                break;
            }
            else if(is_next_symb('(') || is_next_symb('.'))
            {
                compile_subroutine_call();
                break;
            }
            write_token(enum_type_token::IDENTIFIER);
            break;
        case enum_type_token::TRUE:
        case enum_type_token::FALSE:
        case enum_type_token::NULL_:
        case enum_type_token::THIS:
            break;
    }
}

void Compile::compile_expression_list() {
}

bool Compile::is_unary_op() const noexcept {  
    return (is_symb('-') || is_symb('~'));
}

bool Compile::is_binary_op() const noexcept {
    return (is_symb('+') || is_symb('-') || is_symb('*') || is_symb('/') || is_symb('&') || is_symb('|') || is_symb('<') || is_symb('>') || is_symb('='));
}

bool Compile::is_next_symb(const char c) const noexcept{
    return ((it + 1) -> keyword[0] == c);
}

void Compile::compile_subroutine_call() { 
}
