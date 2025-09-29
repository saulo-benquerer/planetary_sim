#include "Log.h"

std::shared_ptr<spdlog::logger> Log::_coreLogger;

void Log::init() {
    spdlog::set_pattern("%^[%T] %n: %v%$");
    _coreLogger = spdlog::stdout_color_mt("BLUEPRINT");
    _coreLogger->set_level(spdlog::level::trace);
}