#pragma once

#include <spdlog/spdlog.h>
#include <spdlog/sinks/stdout_color_sinks.h>
#include <memory>

class Log {
public:
    static void init();
    inline static std::shared_ptr<spdlog::logger>& getCoreLogger() { return _coreLogger; }
private:
    static std::shared_ptr<spdlog::logger> _coreLogger;
};

#define LOG_TRACE(...)    ::Log::getCoreLogger()->trace(__VA_ARGS__)
#define LOG_INFO(...)     ::Log::getCoreLogger()->info(__VA_ARGS__)    
#define LOG_WARN(...)     ::Log::getCoreLogger()->warn(__VA_ARGS__)
#define LOG_ERROR(...)    ::Log::getCoreLogger()->error(__VA_ARGS__)
#define LOG_FATAL(...)    ::Log::getCoreLogger()->fatal(__VA_ARGS__)