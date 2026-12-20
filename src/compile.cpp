#include "compile.h"
#include "iostream"

void Compile::compile_class() {;
    ++it;

    class_name = it -> keyword;

    ++(++it);

    compile_class_var_dec();
    compile_subroutine_dec_and_body();
}

void Compile::compile_class_var_dec() {
    if(!(it -> type_token == enum_type_token::FIELD || it -> type_token == enum_type_token::STATIC)) {
        return;
    }

    bool is_class_var_dec = true;

    while(is_class_var_dec) {
        segment seg;

        switch(it -> type_token) {
            case enum_type_token::STATIC:
                seg = segment::STATIC;
                break;
            case enum_type_token::FIELD:
                seg = segment::LOCAL;
                break;
            default:
                is_class_var_dec = false;
        }

        if(!is_class_var_dec) {
            break;
        }

        ++it;
        func_table.insert_new(seg);

        while(is_symb(',')) {
            ++it;
            func_table.insert_copy();
        }
        ++it;
    }
}

void Compile::compile_subroutine_dec_and_body() {
    bool is_subroutine_dec_and_body = false;
    enum_type_token type_procedure = it -> type_token;

    if(type_procedure == enum_type_token::FUNCTION || type_procedure == enum_type_token::METHOD || type_procedure == enum_type_token::CONSTRUCTOR) {
        is_subroutine_dec_and_body = true;
    }

    while(is_subroutine_dec_and_body) {
        is_subroutine_dec_and_body = false;

        if(type_procedure == enum_type_token::METHOD) {
            func_table.insert_new(segment::THIS);
            it = it - 3;
            is_subroutine_dec_and_body = true;
        }

        output_code.append("function ");
        ++(++it);

        output_code.append(class_name + ".");
        output_code.append(it -> keyword);
        output_code.append("\n");

        ++(++it);

        compile_parameter_list();
        compile_var_dec();

        std::string_view num_local_args = std::to_string(func_table.get_index(segment::LOCAL) - 1);

        output_code.append(num_local_args);
        output_code.append("\n");

        std::cout << "\ncentral_it:" << it -> keyword << std::endl;
        for(auto local_it = it - 5; local_it <= it + 5; ++local_it) {
            std::cout << local_it -> keyword << " ";
        }
        std::cout << std::endl;
        compile_statements();

        type_procedure = it -> type_token;

        if(type_procedure == enum_type_token::CONSTRUCTOR) {
            size_t size = class_table.get_index(segment::STATIC) - 1 + class_table.get_index(segment::LOCAL) - 1;
            std::string_view class_size = std::to_string(size);

            output_code.append("push constant ");
            output_code.append(class_size);
            output_code.append("\n");

            output_code.append("call Memory.alloc 1\n");
            output_code.append("pop pointer 0\n");

            is_subroutine_dec_and_body = true;
        }
        else if(type_procedure == enum_type_token::FUNCTION || type_procedure == enum_type_token::METHOD) {
            is_subroutine_dec_and_body = true;
        }

        ++it;
    }
}

void Compile::compile_parameter_list() {
    if(it -> keyword[0] == ')') {
        ++(++it);
        return;
    }

    func_table.insert_new(segment::ARGUMENT);
    while(is_symb(',')) {
        ++it;
        func_table.insert_new(segment::ARGUMENT);

        if(is_symb('(') || is_symb('[')) {
            ++it;
            compile_expression();
            ++it;
        }
    }

    ++(++it);
}

void Compile::compile_var_dec() {
    if(it -> type_token != enum_type_token::VAR) {
        return;
    }

    ++it;
    func_table.insert_new(segment::LOCAL);

    while(is_symb(',')) {
        ++it;
        func_table.insert_copy();
        if(is_symb('(') || is_symb('[')) {
            ++it;
            compile_expression();
            ++it;
        }
    }

    ++it;
}

void Compile::compile_statements() {
    bool is_statement = true;

    while(is_statement) {
        std::cout << "statement:" << it -> keyword << std::endl;
        switch(it -> type_token) {
            case enum_type_token::LET:
                compile_let_statement();
                break;
            case enum_type_token::IF:
                compile_if_statement();
                ++it;
                break;
            case enum_type_token::WHILE:
                compile_while_statement();
                ++it;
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
    ++it;

    const std::string_view var_name = it -> keyword;
    std::string_view segment = ""; 

    if((segment = func_table.get_segment(var_name)) == "") {
        segment = class_table.get_segment(var_name);
    }

    ++(++it);
    compile_expression();

    output_code.append("pop ");
    output_code.append(segment);
    output_code.append("\n");
}

void Compile::compile_if_statement() {
    std::string_view start_else_name_label = "start_else" + std::to_string(index_label) + '.' + file_name;
    std::string_view end_else_name_label = "end_else" + std::to_string(index_label) + '.' + file_name;
    ++index_label;

    compile_expression();
    ++(++it);
    output_code.append("not\n");

    output_code.append("if-goto ");
    output_code.append(start_else_name_label);
    output_code.append("\n");

    compile_statements();

    output_code.append("goto ");
    output_code.append(end_else_name_label);
    output_code.append("\n");

    output_code.append("label ");
    output_code.append(start_else_name_label);
    output_code.append("\n");

    if(it -> type_token == enum_type_token::ELSE) {
        compile_statements();
        ++it;
    }

    output_code.append("label ");
    output_code.append(end_else_name_label);
    output_code.append("\n");
}

void Compile::compile_while_statement() {
    const std::string_view start_label = "start_while_" + std::to_string(index_label) + '.' + file_name;
    const std::string_view end_label = "end_while_" + std::to_string(index_label) + '.' + file_name;
    ++index_label;

    output_code.append("label ");
    output_code.append(start_label);
    output_code.append("\n");

    compile_expression();
    ++(++it);
    output_code.append("not\n");

    output_code.append("if-goto ");
    output_code.append(end_label);
    output_code.append("\n");

    compile_statements();

    output_code.append("goto ");
    output_code.append(start_label);
    output_code.append("\n");
    
    output_code.append("label ");
    output_code.append(end_label);
    output_code.append("\n");
}

void Compile::compile_do_statement() {
    ++it;
    compile_subroutine_call();
    ++it;
}

void Compile::compile_return_statement() {
    if(!is_next_symb(';')) {
        ++it;
        compile_expression();
    }
    else {
        output_code.append("push constant 0\n");
        it = it + 3;
    }
    output_code.append("return\n");
}

void Compile::compile_expression() {
    std::string_view op = "";
    compile_term();

    while(is_binary_op()) {
        op = it -> keyword;
        ++it;
        compile_term();
        insert_op(op);
    }

    if(!is_symb(',')) {
        ++it;
    }
}

void Compile::compile_term() {
    switch(it -> type_token) {
        case enum_type_token::INT_CONST: {
            output_code.append("push constant ");
            output_code.append(it -> keyword);
            output_code.append("\n");

            ++it; 
        } break;

        case enum_type_token::STRING_CONST: {
            const size_t str_size = it -> keyword.size();

            output_code.append("push constant ");
            output_code.append(std::to_string(str_size) + "\n");

            output_code.append("call String.new 1\n");

            std::string_view code_symb = "";

            for(size_t index = 0; index < str_size; index) {
                code_symb = std::to_string((int)(it -> keyword[index]));

                output_code.append(code_symb);
                output_code.append("\n");

                output_code.append("String.appendChar 1\n");
            }
        } break;

        case enum_type_token::SYMBOL: {
            if(is_unary_op()) {
                std::string_view op = it -> keyword;

                ++it;
                compile_term();
                insert_op(op, true);
                ++it;

                break;
            }
            else if(is_symb('(')) {
                ++it;
                compile_expression();
                break;
            }
        } break;

        case enum_type_token::IDENTIFIER: {
            if(is_next_symb('[')) {
                const std::string_view var_name = it -> keyword;
                std::string_view segment = "";

                if((segment = func_table.get_segment(var_name)) == "") {
                    segment = class_table.get_segment(var_name);
                }

                output_code.append("push ");
                output_code.append(segment);
                output_code.append("\n");

                ++(++it);
                compile_expression();
                ++it;

                output_code.append("add\n");
                output_code.append("pop pointer 1\n");
                output_code.append("push that 0\n");

                ++it;

                break;
            }
            else if(is_next_symb('(') || is_next_symb('.'))
            {
                compile_subroutine_call();
                break;
            }
            std::string_view segment = "";
            if((segment = func_table.get_segment(it -> keyword)) == "") {
                segment = class_table.get_segment(it -> keyword);
            }

            output_code.append("push ");
            output_code.append(segment);
            output_code.append("\n");

            ++it;
        } break;

        case enum_type_token::TRUE: {
            output_code.append("push constatn -1\n");
            it = it + 2;
        } break;

        case enum_type_token::FALSE: {
            output_code.append("push constatn 0\n");
        } break;

        case enum_type_token::NULL_: {
            output_code.append("push constatn 0\n");
        } break;

        case enum_type_token::THIS: {
            ++(++it);

            std::string_view segment = class_table.get_segment(it -> keyword);

            output_code.append("push ");
            output_code.append(segment);
            output_code.append("\n");
        } break;
    }
}

void Compile::compile_expression_list(size_t& num_args) {
    if(it -> keyword[0] == ')') {
        ++it;
        return;
    }

    compile_expression();
    ++num_args;

    while(is_symb(',')) { 
        ++it;
        compile_expression();
        ++num_args;
    }
    --it;
}

void Compile::compile_subroutine_call() {
    std::string class_name_method = "";
    size_t num_args = 1;

    if(is_next_symb('.')) {
        class_name_method = std::string(it -> keyword) + ".";
        ++(++it);
    }

    std::string_view procedure_name = it -> keyword;
    ++it;

    ++it;
    compile_expression_list(num_args);

    output_code.append("call ");
    output_code.append(class_name_method);
    output_code.append(procedure_name);
    output_code.append(" " + std::to_string(num_args) + "\n");
}

bool Compile::is_unary_op() const noexcept {  
    return (is_symb('-') || is_symb('~'));
}

bool Compile::is_binary_op() const noexcept {
    return (is_symb('+') || is_symb('-') || is_symb('*') || is_symb('/') || is_symb('&') || is_symb('|') || is_symb('<') || is_symb('>') || is_symb('='));
}

bool Compile::is_symb(const char c) const noexcept{
    return (it -> keyword[0] == c);
}

bool Compile::is_next_symb(const char c) const noexcept{
    return ((it + 1) -> keyword[0] == c);
}

void Compile::insert_op(std::string_view op, bool is_unary_op) {
    if(op == "+") {
        output_code.append("add\n");
    }
    else if(op == "-") {
        if(is_unary_op) {
            output_code.append("neg\n");
        }
        else {
            output_code.append("sub\n");
        }
    }
    else if(op == "=" && is_next_symb('=')) {
        ++it;
        output_code.append("eq\n");
    }
    else if(op == ">") {
        output_code.append("gt\n");
    }
    else if(op == "<") {
        output_code.append("lt\n");
    }
    else if(op == "And") {
        output_code.append("and\n");
    }
    else if(op == "Or") {
        output_code.append("or\n");
    }
    else if(op == "Not") {
        output_code.append("not\n");
    }
}
