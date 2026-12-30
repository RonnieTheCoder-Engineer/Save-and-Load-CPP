#ifndef SPECIALCMDS_HPP
#define SPECIALCMDS_HPP

#include <iostream>
#include <string>
#include <cctype>
#include <chrono>
#include <thread>
#include <sstream>
#include <vector>
#include <cstdlib>
#include <filesystem>
#include <limits>
namespace fs = std::filesystem;

inline fs::path HOMEDIR() {
    #if defined(_WIN32) || defined(_WIN64)
        const char* userprofile = std::getenv("USERPROFILE");
        return userprofile ? fs::path(userprofile) : fs::path();
    
    #else
        const char* home = std::getenv("HOME");
        return home ? fs::path(home) : fs::path();

    #endif
}

inline bool OSPACES(const std::string &sentence) {
    return std::all_of(sentence.begin(), sentence.end(), [](unsigned char ch) {
        return std::isspace(ch);
    });
}

inline void LINE(std::string &sentence) {
    std::getline(std::cin, sentence);
}

inline void CCIN() {
    std::cin.clear();
}

inline void CBUFFER() {
    std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
}

inline void TCLEAR() {
    #if defined(_WIN32) || defined(_WIN64)
        std::system("cls");
    #else

        std::cout << "\033[r\033[H\033[2J\033[3J";
        std::cout.flush();
        
    #endif
}

inline void SLEEP(double seconds) {
    int ms = static_cast<int>(seconds * 1000.0);
    std::this_thread::sleep_for(std::chrono::milliseconds(ms));
}

inline const std::string STOP = "\033[0m";

inline const std::string RED = "\033[31m";

inline const std::string GREEN = "\033[32m";

inline const std::string YELLOW = "\033[33m";

inline const std::string BLUE = "\033[34m";

inline const std::string MAGENTA = "\033[35m";

inline const std::string CYAN = "\033[36m";

inline std::string TITLE(std::string str) {
    for (char &c : str) c = std::tolower(static_cast<unsigned char>(c));

    const std::vector<std::string> exceptions = {
        "a", "an", "the", "and", "but", "for", "or", "nor",
        "on", "in", "at", "to", "by", "of", "with", "from"
    };

    std::stringstream ss(str);
    std::string word;
    std::vector<std::string> words;

    while (ss >> word) {
        words.push_back(word);
    }

    if (words.empty()) return "";

    std::string result = "";

    for (size_t i = 0; i < words.size(); ++i) {
        bool is_first = (i == 0);
        bool is_last = (i == words.size() - 1);

        bool is_exception = false;
        for(const std::string &ex :exceptions) {
            if (words[i] == ex) {
                is_exception = true;
                break;
            }
        }

        if (is_first || is_last || !is_exception) {
            words[i][0] = std::toupper(static_cast<unsigned char>(words[i][0]));            
        }

        if (!result.empty()) result += " ";
        result += words[i];
    }

    return result;
} 

inline std::string UPPER(std::string word) {
    for(char &c : word) {
        c = std::toupper(static_cast<unsigned char>(c));
    }
    return word;
}

inline std::string LOWER(std::string word) {
    for (char &c : word) {
        c = std::tolower(static_cast<unsigned char>(c));
    }
    return word;
}

#endif
