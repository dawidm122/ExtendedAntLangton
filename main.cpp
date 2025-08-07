#include <iostream>
#include <chrono>

#include "Program.h"

int main(void) {
    std::chrono::steady_clock::time_point begin = std::chrono::steady_clock::now();
    const auto path = "C:/Users/dawid/Desktop/z4b/z4b/InputArgs.txt";
    Program program(path);
    program.startProgram();
    std::chrono::steady_clock::time_point end = std::chrono::steady_clock::now();
    std::cout << "czas trwania programu: " << std::chrono::duration_cast<std::chrono::seconds> (end - begin).count() << "[s]\n";

    return 0;
}