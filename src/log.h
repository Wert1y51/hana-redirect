#pragma once
#include <string>
#include <cstdarg>
namespace Hana {
    void LogInit(const std::wstring& path);
    void LogShutdown();
    void LogInfo(const char* fmt, ...);
    void LogWarn(const char* fmt, ...);
    void LogErr(const char* fmt, ...);
}
