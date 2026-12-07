#include "log.h"
#include <mutex>
#include <cstdio>
#include <ctime>
namespace {
    std::mutex g_mtx; FILE* g_fp = nullptr;
    void WriteV(const char* level, const char* fmt, va_list ap) {
        std::lock_guard<std::mutex> lk(g_mtx);
        if (!g_fp) return;
        time_t t = time(nullptr); tm tmv{}; localtime_s(&tmv, &t);
        fprintf(g_fp, "[%02d:%02d:%02d][%s] ", tmv.tm_hour, tmv.tm_min, tmv.tm_sec, level);
        vfprintf(g_fp, fmt, ap); fputc('\n', g_fp); fflush(g_fp);
    }
}
namespace Hana {
    void LogInit(const std::wstring& p){ std::lock_guard<std::mutex> lk(g_mtx); _wfopen_s(&g_fp, p.c_str(), L"a, ccs=UTF-8"); }
    void LogShutdown(){ std::lock_guard<std::mutex> lk(g_mtx); if (g_fp){ fclose(g_fp); g_fp=nullptr; } }
    void LogInfo(const char* f, ...){ va_list a; va_start(a,f); WriteV("INFO",f,a); va_end(a); }
    void LogWarn(const char* f, ...){ va_list a; va_start(a,f); WriteV("WARN",f,a); va_end(a); }
    void LogErr (const char* f, ...){ va_list a; va_start(a,f); WriteV("ERR ",f,a); va_end(a); }
}
