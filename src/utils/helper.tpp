#include "helper.h"


#include <chrono>
#include <sstream>

#include "logger.h"


template <typename Function>
auto measureExecutionTime(const std::string& label, Function func, bool enabled)
    -> std::invoke_result_t<Function> {

    using ReturnT = std::invoke_result_t<Function>;

    auto start = std::chrono::high_resolution_clock::now();

    std::conditional_t<!std::is_void_v<ReturnT>, ReturnT, int> result{};

    if constexpr (std::is_void_v<ReturnT>) {
        func();
    } else {
        result = func();
    }

    auto end = std::chrono::high_resolution_clock::now();

    if (enabled) {
        std::chrono::duration<double> duration = end - start;
        std::stringstream msg;
        msg << "execution time of [" << label << "()]"
            << " = " << duration.count() << "s";
        Logger::log(msg.str(), Logger::Level::DEBUG);
    }

    if constexpr (std::is_void_v<ReturnT>) {
        return;
    } else {
        return result;
    }
}
