#include "path.h"

bool Path::is_directory() const 
{
    return std::filesystem::is_directory(path_to_file);
}

void Path::init_iterator()
{
    if(is_directory()) {
        current_iter = std::filesystem::directory_iterator(path_to_file); 
    }
}

bool Path::is_jack_extension(const std::filesystem::path& file_name) const
{
    return file_name.extension() == input_extension; 
}

std::string Path::get_name_path_to_next_file()
{
    if(!is_directory() && is_jack_extension(path_to_file)) {
        std::string temp_path = path_to_file;

        ++current_iter;
        path_to_file = current_iter -> path();

        return std::string(temp_path);
    }

       if(current_iter == end_iter) {
       _has_more_files = false;
       return "";
    }

    std::filesystem::path path;
    path = current_iter -> path();

    while(!is_jack_extension(path)) {
        if(++current_iter == end_iter){
            _has_more_files = false;
            return "";
        }
        if(!std::filesystem::is_regular_file(path)) { 
            continue;
        }

        path = current_iter -> path();
    }

    if((++current_iter) == end_iter) {
        _has_more_files = false;
    }

    path_to_file = path.string();
    return path.string();
}

bool Path::has_more_files() const noexcept
{
    return _has_more_files;
}

std::string Path::change_to_xml_extension(std::string_view path_to_change_file) {
    size_t pos_point = path_to_change_file.rfind('.');

    if(pos_point == std::string::npos) {
        return std::string(path_to_change_file) + ".vm";
    }

    return std::string(path_to_change_file.substr(0, pos_point)) + ".vm"; 
    
}

std::string Path::get() const noexcept {
    return path_to_file;
}
