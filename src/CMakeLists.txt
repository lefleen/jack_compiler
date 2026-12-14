add_executable(jack_compiler
    core.cpp
)

target_sources(jack_compiler
    PRIVATE
        file.cpp
        path.cpp  
        token.cpp
        compile.cpp 
        symbol_table.cpp
)
