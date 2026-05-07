#pragma once
#include <iostream>
#include <string>
#include <limits>

inline std::string input_line(const std::string& prompt) {
    std::cout << prompt;
    std::string s;
    std::getline(std::cin, s);
    return s;
}

inline int input_int(const std::string& prompt) {
    while (true) {
        std::cout << prompt;
        int n = 0;
        if (std::cin >> n) {
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            return n;
        }
        std::cin.clear();
        std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
        std::cout << "  숫자를 입력하세요.\n";
    }
}
