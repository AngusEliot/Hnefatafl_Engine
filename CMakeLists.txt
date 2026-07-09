cmake_minimum_required(VERSION 4.2)
project(Hnefatafl_Current)

set(CMAKE_CXX_STANDARD 26)
set(GCC_COVERAGE_COMPILE_FLAGS "-mbmi2 -march=native")
set(CMAKE_CXX_FLAGS "${CMAKE_CXX_FLAGS} ${GCC_COVERAGE_COMPILE_FLAGS}" )



add_executable(Hnefatafl_Current
        mainfile.cpp
        types.h
        timer.h
        io.cpp
        io.h
        types.cpp
        movegen.cpp
        movegen.h
        mainfile.cpp
        engine.h
        tt.cpp
        tt.h
        search.cpp
        makeunmake.cpp
        eval.cpp
        eval.h
        unused/othermovegen.cpp
        unused/dump.cpp
)