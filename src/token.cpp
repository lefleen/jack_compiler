#include "token.h"

bool Token::has_more_tokens() const {
    size_t pos = text_programm.find_first_not_of(' ', index_cur_token);
    return pos != std::string::npos;
}

std::string_view Token::get_next_token() {
    const size_t length = text_programm.length();

    while(index_cur_token < length && std::isspace(text_programm[index_cur_token])) {
        ++index_cur_token;
    }

    if(index_cur_token == std::string::npos) {
        return {};
    }

    size_t end_pos_token = index_cur_token;

    const unsigned char first_symb = static_cast<unsigned char>(text_programm[index_cur_token]);

    if(symbols[first_symb]) {
        return std::string_view(text_programm.data() + index_cur_token++, 1); 
    }
    else if(first_symb == '\"') {
        end_pos_token = text_programm.find('\"', index_cur_token + 1);

        if(end_pos_token != std::string::npos) {
            size_t start = index_cur_token;
            index_cur_token = ++end_pos_token;
            return std::string_view(text_programm.data() + start, end_pos_token - start);
        }
        else {
            end_pos_token = length;
        }
    }
    else {
        while(end_pos_token < length) {
            unsigned char symb = static_cast<unsigned char>(text_programm[end_pos_token]);

            if(symb == ' ' || symbols[symb]) {
                break;
            }

            ++end_pos_token;
        }
    }

    std::string_view result = std::string_view(text_programm.data() + index_cur_token, end_pos_token - index_cur_token);
    index_cur_token = end_pos_token;

    return result;
}

enum_type_token Token::get_type_token(std::string_view token) {
    const int MAX_SIZE_SYMB_TOKEN = 1;

    const unsigned char first_symb = static_cast<unsigned char>(token[0]);
    if(token.empty()) {
        return enum_type_token::ERR_EMPTY_STR;
    }


    if(first_symb == '\"')
        return enum_type_token::STRING_CONST;
    else if(first_symb >= '0' && first_symb <= '9')
        return enum_type_token::INT_CONST;
    else if(enum_type_token type_token = get_enum_keyword(token); type_token != enum_type_token::ERR_NO_FIND_TOKEN)
        return type_token;
    else if(token.length() == MAX_SIZE_SYMB_TOKEN && symbols[first_symb])
        return enum_type_token::SYMBOL;
    else
        return enum_type_token::IDENTIFIER;
}

enum_type_token Token::get_enum_keyword(std::string_view token) const {
    auto it = std::lower_bound(token_enum_table.begin(), token_enum_table.end(), token, [](const token_table& a, std::string_view b) 
            {
                return a.keyword < b;
            });
    if(it != token_enum_table.end() && it->keyword == token) {
        return it->type_token;
    }

    return enum_type_token::ERR_NO_FIND_TOKEN;
}

void Token::delete_one_line_comments() {
    size_t start_comment = text_programm.find("//");
    size_t end_comment = text_programm.find("\n");
    int constrol_digit = 0;

    while(start_comment != std::string::npos) { 
        if(start_comment == 0 || text_programm[start_comment - 1] == '\n') {
            constrol_digit = 1;
        }

        size_t length_comment = end_comment - start_comment + constrol_digit;

        text_programm.erase(start_comment, length_comment);

        start_comment = text_programm.find("//");
        end_comment = text_programm.find("\n", start_comment);

        constrol_digit = 0;
    }
}

void Token::delete_many_lines_comments() {
    size_t start_comment = text_programm.find("/**");
    size_t end_comment = text_programm.find("*/");
    int constrol_digit = 0;

    while(start_comment != std::string::npos) { 
        if(start_comment == 0 || text_programm[start_comment - 1] == '\n') {
            constrol_digit = 3;
        }

        size_t length_comment = end_comment - start_comment + constrol_digit;

        text_programm.erase(start_comment, length_comment);

        start_comment = text_programm.find("/**", ++end_comment);
        end_comment = text_programm.find("*/", start_comment);

        constrol_digit = 0;
    } 
}

void Token::get_token_table(std::vector<token_table>& token_table_)
{
    delete_one_line_comments();
    delete_many_lines_comments();

    while(has_more_tokens()) {
        std::string_view token = get_next_token();
        enum_type_token type_token = get_type_token(token);

        if(type_token == enum_type_token::STRING_CONST) {
            token = token.substr(1, token.length() - 2);
        }

        token_table_.push_back({token, type_token});
    }
}
