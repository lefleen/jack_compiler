#pragma once

#include <string>
#include <fstream>
#include <algorithm>

class File {
    std::string path_to_file = "";

public:
    void read(std::string& text_programm) const;

    void write(const std::string& text_programm, std::string_view path_to_file_) const;

    File(std::string path_to_file) : path_to_file (path_to_file) {};
};
