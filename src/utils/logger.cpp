#include "logger.h"

#include <chrono>
#include <ctime>
#include <iomanip>
#include <iostream>
#include <sstream>

#include "config.h"

Logger::Level Logger::min_level = Logger::Level::INFO;
std::ofstream Logger::log_file;
bool Logger::write_to_file = false;
bool Logger::is_judge_mode = false;

const std::string Logger::RESET = "\033[0m";
const std::string Logger::RED = "\033[31m";
const std::string Logger::GREEN = "\033[32m";
const std::string Logger::YELLOW = "\033[33m";
const std::string Logger::BLUE = "\033[34m";

void Logger::init(bool judge_mode, bool to_file, const std::string& path, bool verbose_flag) {
    is_judge_mode = judge_mode;
    write_to_file = to_file;
    min_level = verbose_flag ? Level::DEBUG : Level::INFO;

    if (write_to_file) {
        log_file.open(path, std::ios::app);
    }

    log("==========================================", Level::MSG);
    log("Tic-tac-toe Game v" + VERSION, Level::MSG);
    log("==========================================", Level::MSG);

    if (write_to_file)
        log(std::format("Logging to file '{}'", path));
}

void Logger::log(const std::string& msg, Level level) {
    if (static_cast<int>(level) < static_cast<int>(min_level))
        return;

    auto now = std::chrono::system_clock::now();
    std::time_t t = std::chrono::system_clock::to_time_t(now);
    std::tm tm;
    localtime_s(&tm, &t);

    std::stringstream timestamp;
    timestamp << std::put_time(&tm, "%H:%M:%S");

    std::string label = levelToString(level);

    std::string formatted;
    if (level == Level::MSG) {
        formatted = msg;
    } else {
        formatted = "[" + timestamp.str() + "][" + label + "] " + msg;
    }

    if (write_to_file && log_file.is_open()) {
        log_file << formatted << std::endl;
        log_file.flush();
    }

    if (!is_judge_mode) {
        if (level != Level::MSG)
            std::cout << getColor(level) << formatted << RESET << std::endl;
        else
            std::cout << formatted << std::endl;
    }
}

std::string Logger::levelToString(Level level) {
    switch (level) {
        case Level::DEBUG:
            return "DEBUG";
        case Level::INFO:
            return "INFO";
        case Level::WARNING:
            return "WARN";
        case Level::ERROR:
            return "ERROR";
        case Level::MSG:
            return "";
        default:
            return "UNKNOWN";
    }
}

std::string Logger::getColor(Level level) {
    switch (level) {
        case Level::DEBUG:
            return BLUE;
        case Level::INFO:
            return GREEN;
        case Level::WARNING:
            return YELLOW;
        case Level::ERROR:
            return RED;
        default:
            return RESET;
    }
}

void Logger::close() {
    if (log_file.is_open()) {
        log_file.close();
    }
}
