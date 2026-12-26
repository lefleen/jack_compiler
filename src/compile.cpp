#include "compile.h"
#include "iostream"

void Compile::compile_class() {
    ++it;
    class_name = it -> keyword;
    it +=  2;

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
                seg = segment::THIS;
                break;
            default:
                is_class_var_dec = false;
        }

        if(!is_class_var_dec) {
            break;
        }

        class_table.insert_new(seg, (it + 1) -> keyword, (it + 2) -> keyword);
        it += 3;

        while(is_symb(',')) {
            ++it;
            class_table.insert_copy(it -> keyword);
            ++it;
        }
        ++it;
    }
}

void Compile::compile_subroutine_dec_and_body() {
    bool is_subroutine_dec_and_body = false;
    enum_type_token type_procedure = it -> type_token;
    it += 2;

    if(type_procedure == enum_type_token::FUNCTION || type_procedure == enum_type_token::METHOD || type_procedure == enum_type_token::CONSTRUCTOR) {
        is_subroutine_dec_and_body = true;
    }

    while(is_subroutine_dec_and_body) {
        std::string temp_string = "";

        is_subroutine_dec_and_body = false;

        if(type_procedure == enum_type_token::METHOD) {
            temp_string.append("push argument 0\n");
            temp_string.append("pop pointer 0\n");

            func_table.insert_new(segment::ARGUMENT, class_name, "this");

            is_subroutine_dec_and_body = true;
        }

        output_code.append("function ");

        output_code.append(class_name + ".");
        output_code.append(it -> keyword);
        ++it;

        ++it;
        compile_parameter_list();
        it += 2;

        compile_var_dec();

        std::string num_local_args = std::to_string(func_table.get_index(segment::LOCAL)); 

        output_code.append(" ");  
        output_code.append(num_local_args);
        output_code.append("\n");

        if(type_procedure == enum_type_token::CONSTRUCTOR) {
            size_t size = class_table.get_index(segment::THIS) + 1;
            std::string_view class_size = std::to_string(size);

            output_code.append("push constant ");
            output_code.append(class_size);
            output_code.append("\n");

            output_code.append("call Memory.alloc 1\n");
            output_code.append("pop pointer 0\n");

            is_subroutine_dec_and_body = true;
        }
        else if(type_procedure == enum_type_token::FUNCTION) {
            is_subroutine_dec_and_body = true;
        }

        output_code.append(temp_string);

        compile_statements();
        ++it;

        if (is_symb('}')) {
            return;
        }

        type_procedure = it -> type_token;
        it += 2;

        func_table.reset();
    }
}

void Compile::compile_parameter_list() {
    if(is_symb(')')) {
        return;
    }

    func_table.insert_new(segment::ARGUMENT, it -> keyword, (it + 1) -> keyword);
    it += 2;

    while(is_symb(',')) {
        ++it;
        func_table.insert_new(segment::ARGUMENT, it -> keyword, (it + 1) -> keyword);
        it += 2;

        if(is_symb('(') || is_symb('[')) {
            compile_expression();
            ++it;
        }
    }
}

void Compile::compile_var_dec() {
    if(it -> type_token != enum_type_token::VAR) {
        return;
    }

    while(it -> type_token == enum_type_token::VAR) {
        ++it;
        func_table.insert_new(segment::LOCAL, it -> keyword, (it + 1) -> keyword);
        it += 2;

        while(is_symb(',')) {
            ++it;

            func_table.insert_copy(it -> keyword);
            ++it;

            if(is_symb('(') || is_symb('[')) {
                compile_expression();
            }
        }
        ++it;
    }
}

void Compile::compile_statements() {
    bool is_statement = true;

    while(is_statement) {
        //std::cout << "one:" << it -> keyword << std::endl << (it + 1) -> keyword << std::endl << std::endl;;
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
    ++it;

    const std::string_view var_name = it -> keyword;
    std::string_view segment = ""; 

    if((segment = func_table.get_segment(var_name)) == "") {
        segment = class_table.get_segment(var_name);
    }

    if(is_next_symb('[')) {
        output_code.append("push ");
        output_code.append(segment);
        output_code.append("\n");

        it += 2;
        compile_expression();

        output_code.append("add\n");

        ++it;
    }

    ++it;
    compile_expression();
    if(is_symb(']')) {
        std::string_view temp_index = std::to_string(func_table.get_index(segment::TEMP));

        output_code.append("pop temp ");
        output_code.append(temp_index);
        output_code.append("\n");
        output_code.append("pop pointer 1\n");
        output_code.append("push temp ");
        output_code.append(temp_index);
        output_code.append("\n");
        output_code.append("pop that 0\n");

        func_table.insert_new(segment::TEMP, "Array", "that");

        ++it;
    }
    else {
        output_code.append("pop ");
        output_code.append(segment);
        output_code.append("\n");
    }

    ++it;
}

void Compile::compile_if_statement() {
    it += 2;

    const std::string start_else_name_label = "start_if_" + std::to_string(index_label) + "." + file_name;
    const std::string end_else_name_label = "end_if_" + std::to_string(index_label) + '.' + file_name;
    ++index_label;

    compile_expression();
    it += 2;

    output_code.append("not\n");

    output_code.append("if-goto ");
    output_code.append(start_else_name_label);
    output_code.append("\n");

    compile_statements();
    ++it;

    output_code.append("goto ");
    output_code.append(end_else_name_label);
    output_code.append("\n");

    output_code.append("label ");
    output_code.append(start_else_name_label);
    output_code.append("\n");

    if(it -> type_token == enum_type_token::ELSE) {
        it += 2;
        compile_statements();
        ++it;
    }

    output_code.append("label ");
    output_code.append(end_else_name_label);
    output_code.append("\n");
}

void Compile::compile_while_statement() {
    it += 2;
    const std::string_view start_label = "start_while_" + std::to_string(index_label) + '.' + file_name;
    const std::string_view end_label = "end_while_" + std::to_string(index_label) + '.' + file_name;
    ++index_label;

    output_code.append("label ");
    output_code.append(start_label);
    output_code.append("\n");

    compile_expression();
    it += 2;

    output_code.append("not\n");

    output_code.append("if-goto ");
    output_code.append(end_label);
    output_code.append("\n");

    compile_statements();
    ++it;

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
    ++it;

    if(is_symb(';')) {
        output_code.append("push constant 0\n");
    }
    else {
        compile_expression();
    }
    output_code.append("return\n");

    ++it;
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

            for(size_t index = 0; index < str_size; ++index) {
                code_symb = std::to_string((int)(it -> keyword[index]));

                output_code.append(code_symb);
                output_code.append("\n");

                output_code.append("call String.appendChar 1\n");
            }

            ++it;
        } break;

        case enum_type_token::SYMBOL: {
            if(is_unary_op()) {
                std::string_view op = it -> keyword;

                ++it;
                compile_term();
                insert_op(op, true);

                break;
            }
            else if(is_symb('(')) {
                ++it;
                compile_expression();
                ++it;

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

                it += 2;
                compile_expression();

                output_code.append("add\n");
                output_code.append("pop pointer 1\n");
                output_code.append("push that 0\n");

                break;
            }
            else if(is_next_symb('(') || is_next_symb('.'))
            {
                compile_subroutine_call();
                break;
            }
            else {
            std::string_view segment = "";
                if((segment = func_table.get_segment(it -> keyword)) == "") {
                    segment = class_table.get_segment(it -> keyword);
                }

                output_code.append("push ");
                output_code.append(segment);
                output_code.append("\n");

                ++it;
            }
        } break;

        case enum_type_token::TRUE: {
            output_code.append("push constant -1\n");

            ++it;
        } break;

        case enum_type_token::FALSE: {
            output_code.append("push constant 0\n");

            ++it;
        } break;

        case enum_type_token::NULL_: {
            output_code.append("push constant 0\n");

            ++it;
        } break;

        case enum_type_token::THIS: {
            std::string_view segment = std::to_string(class_table.get_index(segment::THIS));

            output_code.append("push pointer 0\n");

            ++it;
        } break;
    }
}

void Compile::compile_expression_list(size_t& num_args) {
    if(is_symb(')')) {
        return;
    }

    compile_expression();
    ++num_args;

    while(is_symb(',')) {
        ++it; 
        compile_expression();
        ++num_args;
    }
}

void Compile::compile_subroutine_call() {
    std::string class_name_method = "";
    size_t num_args = 0;

    if (is_next_symb('.') && func_table.get_segment(it -> keyword) == "" && class_table.get_segment(it -> keyword) == "") {
        class_name_method.append(std::string(it -> keyword) + ".");

        it += 2;
    }
    else {
        if(is_next_symb('.')) {
            std::string_view segment;
            std::string_view name = func_table.get_type(it -> keyword);

            if((segment = func_table.get_segment(it -> keyword)) == "") {
                segment = class_table.get_segment(it -> keyword);
                name = class_table.get_type(it -> keyword);
            }
            
            output_code.append("push ");
            output_code.append(segment);
            output_code.append("\n");

            class_name_method.append(name);
            class_name_method.append(".");

            it += 2;
        }
        else {
            output_code.append("push pointer 0\n");

            class_name_method.append(class_name);
            class_name_method.append("."); 
        }

        ++num_args;
    } 

    std::string_view name_procedure = it -> keyword;
    it += 2;

    compile_expression_list(num_args);
    ++it;

    output_code.append("call ");
    output_code.append(class_name_method);
    output_code.append(name_procedure);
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
    else if(op == "*") {
        output_code.append("call Math.multiply 2\n");
    }
    else if(op == "/") {
        output_code.append("call Math.divide 2\n");
    }
    else if(op == ">") {
        output_code.append("gt\n");
    }
    else if(op == "<") {
        output_code.append("lt\n");
    }
    else if(op == "&") {
        output_code.append("and\n");
    }
    else if(op == "|") {
        output_code.append("or\n");
    }
    else if(op == "!") {
        output_code.append("not\n");
    }
}
