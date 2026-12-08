#pragma once

#include <string_view>
#include <vector>
#include <string>

#include "compile.h"
#include "file.h"
#include "path.h"
#include "token.h"

void core_programm(std::string_view path_to_all);

int main(int argc, char* argv[]);
