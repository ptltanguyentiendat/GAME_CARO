#pragma once

#include <fstream>
#include <string>

class Logger {
public:
    enum class Level {
        DEBUG,
        INFO,
        WARNING,
        ERROR,
        MSG,
    };

    static void init(bool judge_mode, bool to_file = true,
                     const std::string& path = "log.txt",
                     bool verbose_flag = false);

    static void log(const std::string& msg, Level level = Level::INFO);
    static void close();

    static std::string levelToString(Level level);
    static std::string getColor(Level level);

    static const std::string RESET;
    static const std::string RED;
    static const std::string GREEN;
    static const std::string YELLOW;
    static const std::string BLUE;

private:
    Logger() = default;
    ~Logger() = default;
    Logger(const Logger&) = delete;
    Logger& operator=(const Logger&) = delete;

    static Level min_level;
    static std::ofstream log_file;
    static bool write_to_file;
    static bool is_judge_mode;
};
