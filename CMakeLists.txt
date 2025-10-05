cmake_minimum_required(VERSION 3.31)
project(Threads_TPE C)

set(CMAKE_C_STANDARD 17)

add_executable(Threads_TPE
        main.c
        file_generator.c
        data_processor.c
        api_simulator.c
)