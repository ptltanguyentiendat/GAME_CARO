#include "interaction.h"

#include <chrono>
#include <cctype>
#include <format>
#include <iostream>
#include <sstream>
#include <string>
#include <thread>

#include "../utils/logger.h"


TerminalInteraction::TerminalInteraction() {
}


void TerminalInteraction::init(const RunConfig& config) {
    initInteraction(config);
}


void TerminalInteraction::initInteraction(const RunConfig& config) {
    cin_backup = nullptr;

    if (!config.interactive && !config.input_file.empty()) {
        global_file_in.open(config.input_file);
        if (global_file_in.is_open()) {
            cin_backup = std::cin.rdbuf();
            std::cin.rdbuf(global_file_in.rdbuf());

            Logger::log(std::format("redirected cin to: {}", config.input_file));
        } else {
            Logger::log("failed to open input file, using console.", Logger::Level::ERROR);
        }
    }
}


void TerminalInteraction::closeInteraction() {
    if (cin_backup) {
        std::cin.rdbuf(cin_backup);
        Logger::log("fallback using 'std::cin' input stream.");
    }

    if (global_file_in.is_open()) {
        global_file_in.close();
    }
}


bool TerminalInteraction::validateInput(const std::string& input) {
    if (input.empty()) return false;
    for (char c : input) {
        if (!std::isdigit(c)) return false;
    }
    return true;
}


bool TerminalInteraction::getInput(int* val) {
    std::string input;
    if (!std::getline(std::cin, input)) {
        if (std::cin.eof()) throw QuitException();
        std::cin.clear();
        return false;
    }

    auto start = input.find_first_not_of(" \t\r\n");
    if (start == std::string::npos) return false;
    auto end = input.find_last_not_of(" \t\r\n");
    input = input.substr(start, end - start + 1);

    if (!validateInput(input)) {
        return false;
    }
    try {
        *val = std::stoi(input);
        return true;
    } catch (...) {
        return false;
    }
}


void TerminalInteraction::pause(int timeout) {
    if (timeout > 0) {
        std::this_thread::sleep_for(std::chrono::milliseconds(timeout));
    } else {
        std::cout << "\nPress Enter to continue...";
        std::cin.get();
    }
}


bool TerminalInteraction::selectSize(int* size) {
    int val = 0;
    if (!getInput(&val)) return false;
    if (val >= BOARD_N_MIN && val <= BOARD_N_MAX) {
        *size = val;
        return true;
    }
    return false;
}


bool TerminalInteraction::selectGoal(int* goal, const int size) {
    int val = 0;
    if (!getInput(&val)) return false;
    if (val >= 3 && val <= size) {
        *goal = val;
        return true;
    }
    return false;
}


bool TerminalInteraction::selectGameMode(GameMode* mode) {
    int val = 0;
    if (!getInput(&val)) return false;
    if (val == 1) *mode = GameMode::PVP;
    else if (val == 2) *mode = GameMode::PVE;
    else if (val == 3) *mode = GameMode::EVE;
    else return false;
    return true;
}


bool TerminalInteraction::selectBotLevel(BotLevel* levels, const int index) {
    int val = 0;
    if (!getInput(&val)) return false;
    if (val == 1) levels[index] = BotLevel::EASY;
    else if (val == 2) levels[index] = BotLevel::MEDIUM;
    else if (val == 3) levels[index] = BotLevel::HARD;
    else return false;
    return true;
}


bool TerminalInteraction::getPlayerMove(int* row, int* col) {
    std::string line;
    if (!std::getline(std::cin, line)) {
        if (std::cin.eof()) throw QuitException();
        std::cin.clear();
        return false;
    }
    std::istringstream iss(line);
    int r, c;
    if (!(iss >> r >> c)) return false;
    *row = r;
    *col = c;
    return true;
}


bool TerminalInteraction::pollPlayerMove(int* row, int* col) {
    if (getPlayerMove(row, col)) return true;
    std::cout << "\nInvalid format! Enter two integers: row col (e.g. 3 7, 0-based).\n";
    std::this_thread::sleep_for(std::chrono::seconds(1));
    return false;
}


void TerminalInteraction::close() {
    closeInteraction();
}
