#include <iostream>
#include <cctype>
#include <map>
#include <algorithm>
#include <vector>
#include <climits>
#include <fstream>
#include <sstream>
#include <cstdlib>
#include <specialcmds.hpp>

std::string Playername(std::string& player) {
    bool new_word = true;

    while(true) {
        if (player.empty() || OSPACES(player)) {
            std::cout << "\nError. No username detected!\n\n";
            SLEEP(2);
            TCLEAR();
            return "Error Code: -1, Invalid input.";
            break;
        }

        else {
            while(!player.empty() && std::isspace(player.front())) {
                player.erase(0, 1);
            }

            while(!player.empty() && std::isspace(player.back())) {
                player.erase(player.length() - 1, 1);
            }

            auto it = player.begin();
            while(it != player.end()) {
                if (*it == '$' || *it == '#' || *it == '*' || *it == '@') {
                    it = player.erase(it);
                }

                else {
                    ++it;
                }
            }

            for (char& c : player) {
                c = static_cast<char>(std::toupper(static_cast<unsigned char>(c)));
            }
        }

        if (!player.empty()) {
            char* FC = &player.front();
            char* LC = &player.back();

            if (*FC == '_') {
                std::cout << "\nWarning: " << player << " starts with an underscore.\n";
                SLEEP(2);
            }

            if (*LC == '_') {
                std::cout << "\nWarning: " << player << " ends with an underscore.\n";
                SLEEP(2);
            }

            
        }

        break;
    }

    return player;
}

void LoadFromFile(std::map<std::string, int>& leaderboard, const std::string& filename) {
    #if defined(_WIN32) || defined(_WIN64)
        std::string path = "Data\\" + filename;
    #else

        std::string path = "Data/" + filename;
    #endif
    
    std::ifstream file(path);

    if(!file.is_open()) {
        std::cout << "\nError: Could not find or open " << path << "\n\n";
        SLEEP(2);
        return;
    }

    std::string line;
    while(std::getline(file, line)) {
        if (line.empty()) {
            continue;
        }

        std::stringstream ss(line);
        std::string player_name;
        int score;

        if (ss >> player_name >> score) {
            player_name = Playername(player_name);

            if(player_name.rfind("Error Code:", 0) == 0) continue;
            leaderboard[player_name] = score;
        }
    }

    file.close();
}

void SaveToFile(const std::map<std::string, int>& leaderboard, const std::string& filename) {
    #if defined(_WIN32) || defined(_WIN64)
        std::system("if not exist Data mkdir Data");
        std::string path = "Data\\" + filename;
        
    #else
        std::system("mkdir -p Data");
        std::string path = "Data/" + filename;
    #endif

    std::ofstream file(path);
    
    if(!file.is_open()) {
        std::cout << "\nError: Could not save data to " << filename << "\n";
        SLEEP(2);
        return;
    }

    for (const auto& [name, score] : leaderboard) {
        file << name << " " << score << "\n";
    }

    file.close();
}

void OrderByScore(std::map<std::string, int> map) {
    TCLEAR();
    std::vector<std::pair<std::string, int>> sorted_map(map.begin(), map.end());

    std::sort(sorted_map.begin(), sorted_map.end(), [](const auto& a, const auto& b) {
        return a.second > b.second;
    });

    int rank = 0;
    int count = 0;
    int last_score = INT_MIN;
    bool tied = false;
    int tie_counter = 0;

    std::cout << "\nLeaderboard\n";
    for(const auto& [name, score] : sorted_map) {
        ++count;

        if (count == 1 || score != last_score) {
            if (tied) {
                rank = count - tie_counter;
                tied = false;
            }

            else {
                rank = count;
            }
        }

        else {
            tied = true;
            ++tie_counter;
        }

        last_score = score;

        if (rank == 1) {
            std::cout << "\033[38;5;220m" << "\n" << rank << ") " << name << ": " << score << STOP << "\n";
        }

        else if (rank == 2) {
            std::cout << "\033[38;5;8m" << "\n" << rank << ") " << name << ": " << score << STOP << "\n";
        }

        else if (rank == 3) {
            std::cout << "\033[38;2;205;127;50m" << "\n" << rank << ") " << name << ": " << score << STOP << "\n";

        }

        else {
            std::cout << "\n" << rank << ") " << name << ": " << score << "\n";
        }
    }
}

int main() {
    std::string option;
    std::map<std::string, int> leaderboard = {};
    
    while(true) {
        TCLEAR();
        std::cout << "Welcome to the leaderboard database!\n\nPick a command:\n";
        std::cout << GREEN << "\nPress 1 to import a leaderboard file." << STOP << "\n";

        if (leaderboard.size() == 0) {
            std::cout << RED << "\nPress 2 to export the leaderboard. (First import a file to the leaderboard!)" << STOP << "\n";
            std::cout << RED << "\nPress 3 to order the leaderboard. (First import a file to the leaderboard!)" << STOP << "\n\n";
        }

        else {
            std::cout << GREEN << "\nPress 2 to export the leaderboard." << STOP << "\n";
            std::cout << GREEN << "\nPress 3 to order the leaderboard." << STOP << "\n\n";
        }

        LINE(option);

        if (option == "1") {
            TCLEAR();
            std::string filename;
            std::cout << "\nEnter a valid leaderboard file (e.g. text.txt): \n\n";
            LINE(filename);
            LoadFromFile(leaderboard, filename);
        }

        else if (option == "2" && leaderboard.size() > 0) {
            TCLEAR();
            std::string custom_filename;
            std::cout << "\nEnter a valid leaderboard file (e.g. text.txt): \n\n";
            LINE(custom_filename);
            SaveToFile(leaderboard, custom_filename);
        }

        else if (option == "2" && leaderboard.size() == 0) {
            std::cout << "\nFirst add a leaderboard file!\n\n";
            SLEEP(2);
        }

        else if (option == "3") {
            OrderByScore(leaderboard);
            std::cout << "\nPress any key to continue:\n\n";
            CBUFFER();
        }
    }
}
