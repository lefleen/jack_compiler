#pragma once

#include <filesystem>
#include <fstream>
#include <string>
#include <string_view>

class Path
{
private:
    std::filesystem::directory_iterator current_iter;
    std::filesystem::directory_iterator end_iter;

    bool _has_more_files = true;

    static constexpr std::string_view input_extension = ".jack";

    std::string path_to_file;

    bool is_directory() const;

    void init_iterator();

    bool is_jack_extension(const std::filesystem::path& file_name) const;

public:
    std::string get_name_path_to_next_file();

    std::string change_to_xml_extension(std::string_view path_to_change_file);

    bool has_more_files() const noexcept;

    std::string get() const noexcept;

    Path(std::string_view path_to_file) {
        this -> path_to_file = std::filesystem::canonical(path_to_file).string();

        init_iterator();
    }
};
