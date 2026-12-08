#include "file.h"

void File::read(std::string& text_programm) const {
    std::ifstream file(path_to_file, std::ios::ate | std::ios::binary);

    if(!file.is_open()) {
        return;
    }

    const size_t file_size = file.tellg();

    file.seekg(0, std::ios::beg);

    text_programm.resize(file_size);

    file.read(text_programm.data(), file_size);
    
    if(text_programm.empty()) { 
        return;
    }
}

void File::write(const std::string& text_programm, std::string_view path_to_file_) const {
    std::ofstream file(path_to_file_.data(), std::ios::ate);

    if(!file.is_open() || text_programm.empty()) {
        return;
    }

    file.write(text_programm.data(), text_programm.size());
}
