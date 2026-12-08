#include "compile.h"

void Compile::compile_class() {
    write_open_token("class");
    write_token(enum_type_token::KEYWORD);
    write_token(enum_type_token::IDENTIFIER);
    write_token(enum_type_token::SYMBOL);
    while (it -> type_token == enum_type_token::STATIC || it -> type_token == enum_type_token::FIELD) {
        compile_class_var_dec();
    }
    while (!is_symb('}')) {
        compile_subroutine_dec();
    }
    write_token(enum_type_token::SYMBOL);
    write_close_token("class");
}

void Compile::compile_class_var_dec() {
    write_open_token("classVarDec");
    switch(it -> type_token) {
        case enum_type_token::STATIC:
            compile_static();
            break;
        case enum_type_token::FIELD:
            compile_field();
            break;
    }
    write_close_token("classVarDec");
}

void Compile::compile_static() {
    write_token(enum_type_token::KEYWORD);
    compile_type();
    write_token(enum_type_token::IDENTIFIER);
    while(is_symb(',')) {
        write_token(enum_type_token::SYMBOL);
        write_token(enum_type_token::IDENTIFIER);
    }
    write_token(enum_type_token::SYMBOL);
}

void Compile::compile_field() {
    write_token(enum_type_token::KEYWORD);
    compile_type();
    write_token(enum_type_token::IDENTIFIER);
    while(is_symb(',')) {
        write_token(enum_type_token::SYMBOL);
        write_token(enum_type_token::IDENTIFIER);
    }
    write_token(enum_type_token::SYMBOL);
}


void Compile::compile_subroutine_dec() {
    write_open_token("subroutineDec");
    switch(it -> type_token) {
        case enum_type_token::FUNCTION:
            compile_function();
            break;
        case enum_type_token::CONSTRUCTOR:
            compile_constructor();
            break;
        case enum_type_token::METHOD:
            compile_method();
            break;
    }
    write_close_token("subroutineDec");
}

void Compile::compile_subroutine_body() {
    write_open_token("subroutineBody");
    write_token(enum_type_token::SYMBOL);
    while(it -> type_token == enum_type_token::VAR) {
        compile_var_dec();
    }
    compile_statements();
    write_token(enum_type_token::SYMBOL);
    write_close_token("subroutineBody");
}

void Compile::compile_function() {
    write_token(enum_type_token::KEYWORD);
    compile_type();
    write_token(enum_type_token::IDENTIFIER);
    write_token(enum_type_token::SYMBOL);
    compile_parameter_list();
    write_token(enum_type_token::SYMBOL);
    compile_subroutine_body();
}

void Compile::compile_method() {
    write_token(enum_type_token::KEYWORD);
    compile_type();
    write_token(enum_type_token::IDENTIFIER);
    write_token(enum_type_token::SYMBOL);
    compile_parameter_list();
    write_token(enum_type_token::SYMBOL);
    compile_subroutine_body();
}

void Compile::compile_constructor() {
    write_token(enum_type_token::KEYWORD);
    compile_type();
    write_token(enum_type_token::IDENTIFIER);
    write_token(enum_type_token::SYMBOL);
    compile_parameter_list();
    write_token(enum_type_token::SYMBOL);
    compile_subroutine_body();
}

void Compile::compile_parameter_list() {
    write_open_token("parameterList");
    if(!is_symb(')')) {
        while(true) {
            compile_type();
            write_token(enum_type_token::IDENTIFIER);
            if(!is_symb(',')) {
                break;
            }
            write_token(enum_type_token::SYMBOL);
        }
    }
    write_close_token("parameterList");
}

void Compile::compile_var_dec() {
    write_open_token("varDec");
    write_token(enum_type_token::KEYWORD);
    compile_type();
    while(true) {
        write_token(enum_type_token::IDENTIFIER);
        if(is_symb(';')) {
            break;
        }
        write_token(enum_type_token::SYMBOL);
    }
    write_token(enum_type_token::SYMBOL);
    write_close_token("varDec");
}

void Compile::compile_type() {
    switch(it -> type_token) {
        case enum_type_token::INT:
            compile_int();
            break;
        case enum_type_token::CHAR:
            compile_char();
            break;
        case enum_type_token::BOOLEAN:
            compile_boolean();
            break;
        case enum_type_token::VOID:
            compile_void();
            break;
        default:
            compile_user_type();
    }
}

void Compile::compile_statements() {
    write_open_token("statements");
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
    write_close_token("statements");
}

void Compile::compile_let_statement() {
    write_open_token("letStatement");
    write_token(enum_type_token::KEYWORD);
    write_token(enum_type_token::IDENTIFIER);
    if(is_symb('[')) {
        compile_square_brackets();
    }
    write_token(enum_type_token::SYMBOL);
    compile_expression();
    write_token(enum_type_token::SYMBOL);
    write_close_token("letStatement");
}

void Compile::compile_if_statement() {
    write_open_token("ifStatement");
    write_token(enum_type_token::KEYWORD);
    compile_round_brackets();                  
    compile_braces();                          
    if(it -> type_token == enum_type_token::ELSE) {
        compile_else_statement();
    }
    write_close_token("ifStatement");
}

void Compile::compile_else_statement() { 
    write_token(enum_type_token::KEYWORD);
    compile_braces();
}

void Compile::compile_while_statement() {
    write_open_token("whileStatement");
    write_token(enum_type_token::KEYWORD);
    compile_round_brackets();
    compile_braces();
    write_close_token("whileStatement");
}

void Compile::compile_do_statement() {
    write_open_token("doStatement");
    write_token(enum_type_token::KEYWORD);
    compile_subroutine_call();
    write_token(enum_type_token::SYMBOL);
    write_close_token("doStatement");
}

void Compile::compile_return_statement() {
    write_open_token("returnStatement");
    write_token(enum_type_token::KEYWORD);
    if(!is_symb(';')) {
        compile_expression();
    }
    write_token(enum_type_token::SYMBOL);
    write_close_token("returnStatement");
}

void Compile::compile_expression() {
    write_open_token("expression");
    compile_term();
    while(is_binary_op()) {
        if(it -> keyword[0] == '<') {
            write_token(enum_type_token::LT);
        }
        else if(it -> keyword[0] == '>') {
            write_token(enum_type_token::GT);
        }
        else if(it -> keyword[0] == '"') {
            write_token(enum_type_token::QUOT);
        }
        else if(it -> keyword[0] == '&') {
            write_token(enum_type_token::AMP);
        }
        else {
            write_token(enum_type_token::SYMBOL);
        }
        compile_term();
    }
    write_close_token("expression");
}

void Compile::compile_term() {
    write_open_token("term");
    switch(it -> type_token) {
        case enum_type_token::INT_CONST:
            write_token(enum_type_token::INT_CONST); 
            break;
        case enum_type_token::STRING_CONST:
            write_token(enum_type_token::STRING_CONST); 
            break;
        case enum_type_token::SYMBOL:
            if(is_unary_op()) {
                write_token(enum_type_token::SYMBOL); 
                compile_term();
                break;
            }
            else if(is_symb('(')) {
                compile_round_brackets();
                break;
            }
            break;
        case enum_type_token::IDENTIFIER:
            if(is_next_symb('[')) {
                write_token(enum_type_token::IDENTIFIER); 
                compile_square_brackets();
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
            write_token(enum_type_token::KEYWORD);
            break;
    }
    write_close_token("term");
}

void Compile::compile_expression_list() {
    write_open_token("expressionList");
    if(!is_symb(')')) {
        while(true) {
            compile_expression();
            if(!is_symb(',')) {
                break;
            }
            write_token(enum_type_token::SYMBOL);
        }
    }
    write_close_token("expressionList");
}

void Compile::write_open_token(const std::string_view str) {
    output_code.append(deep_tab * 2, ' ');
    output_code.append("<");
    output_code.append(str);
    output_code.append(">\n");
    ++deep_tab;
}

void Compile::write_close_token(const std::string_view str) {
    --deep_tab;
    output_code.append(deep_tab * 2, ' ');
    output_code.append("</");
    output_code.append(str);
    output_code.append(">\n");
}

void Compile::write_token(const enum_type_token type_token) {
    std::string_view str;
    std::string_view keyword;

    switch(type_token) {
        case enum_type_token::INT_CONST:
            str = "integerConstant";
            keyword = it -> keyword;
            break;
        case enum_type_token::STRING_CONST:
            str = "stringConstant";
            keyword = it -> keyword;
            break;
        case enum_type_token::SYMBOL:
            str = "symbol";
            keyword = it -> keyword;
            break;
        case enum_type_token::IDENTIFIER:
            str = "identifier";
            keyword = it -> keyword;
            break;
        case enum_type_token::KEYWORD:
            str = "keyword";
            keyword = it -> keyword;
            break;
        case enum_type_token::LT:
            str = "symbol";
            keyword = "&lt;";
            break;
        case enum_type_token::GT:
            str = "symbol";
            keyword = "&gt;";
            break;
        case enum_type_token::QUOT:
            str = "symbol";
            keyword = "&quot;";
            break;
        case enum_type_token::AMP:
            str = "symbol";
            keyword = "&amp;";
            break;
        default:
            str = "";
            keyword = it -> keyword;
    }

    output_code.append(deep_tab * 2, ' ');
    output_code.append("<");
    output_code.append(str);
    output_code.append("> ");
    output_code.append(keyword);
    output_code.append(" </");
    output_code.append(str);
    output_code.append(">\n");
    ++it;
}

bool Compile::is_unary_op() const noexcept {  
    return (is_symb('-') || is_symb('~'));
}

bool Compile::is_binary_op() const noexcept {
    return (is_symb('+') || is_symb('-') || is_symb('*') || is_symb('/') || is_symb('&') || is_symb('|') || is_symb('<') || is_symb('>') || is_symb('='));
}

void Compile::compile_int() {
    write_token(enum_type_token::KEYWORD);
}

void Compile::compile_char() {
    write_token(enum_type_token::KEYWORD);
} 

void Compile::compile_boolean() {
    write_token(enum_type_token::KEYWORD);
} 

void Compile::compile_void() {
    write_token(enum_type_token::KEYWORD);
}

void Compile::compile_user_type() {
    write_token(enum_type_token::IDENTIFIER);
} 

bool Compile::is_symb(const char c) const noexcept{
    return (it -> keyword[0] == c);
}

bool Compile::is_next_symb(const char c) const noexcept{
    return ((it + 1) -> keyword[0] == c);
}

void Compile::compile_round_brackets() {
    write_token(enum_type_token::SYMBOL);
    compile_expression();
    write_token(enum_type_token::SYMBOL);
}

void Compile::compile_square_brackets() {
    write_token(enum_type_token::SYMBOL);
    compile_expression();
    write_token(enum_type_token::SYMBOL);
}

void Compile::compile_braces() {
    write_token(enum_type_token::SYMBOL);
    compile_statements();
    write_token(enum_type_token::SYMBOL);
}

void Compile::compile_subroutine_call() { 
    write_token(enum_type_token::IDENTIFIER);
    if(is_symb('.')) {
        write_token(enum_type_token::SYMBOL);
        write_token(enum_type_token::IDENTIFIER);
    }
    write_token(enum_type_token::SYMBOL);
    compile_expression_list();
    write_token(enum_type_token::SYMBOL);
}
