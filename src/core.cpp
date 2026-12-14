#include "core.h"

void core_programm(std::string_view path_to_all) {
    std::string path_to_file = "";
    std::string text_programm = "";
    std::string output_code = "";

    std::vector<token_table> _token_table {};

    Path path(path_to_all);

    while(path.has_more_files()) {
        path_to_file = path.get_name_path_to_next_file();

        if(path_to_file.empty()) {
            break;
        }

        File file(path_to_file);
        file.read(text_programm);

        Token token(text_programm);
        token.get_token_table(_token_table);

        Compile compilator(_token_table.begin(), path_to_file);
        compilator.compile_class();
        output_code = compilator.get();

        path_to_file = path.change_to_xml_extension(path_to_file);
        file.write(output_code, path_to_file);

        _token_table.erase(_token_table.begin(), _token_table.end());
    }
}

int main(int argc, char* argv[]) {
    if(argc > 1) {
        core_programm(argv[1]);
    }

    return 0;
}
