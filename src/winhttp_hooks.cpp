#include "hooks.h"
#include "config.h"
#include "log.h"
#include <MinHook.h>
#include <winhttp.h>
#include <string>
#include <set>
#include <mutex>
namespace {
    std::mutex g_lock;
    std::set<HINTERNET> g_redirected;
    HINTERNET Track(HINTERNET h, bool redirected){
        std::lock_guard<std::mutex> lk(g_lock);
        if (h && redirected) g_redirected.insert(h); else g_redirected.erase(h);
        return h;
    }
    bool IsRedirected(HINTERNET h){ std::lock_guard<std::mutex> lk(g_lock); return g_redirected.count(h) != 0; }
    using C_t = HINTERNET(WINAPI*)(HINTERNET,LPCWSTR,INTERNET_PORT,DWORD_PTR);
    using O_t = HINTERNET(WINAPI*)(HINTERNET,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR*,DWORD);
    using W_t = HINTERNET(WINAPI*)(HINTERNET,DWORD_PTR);
    C_t o_Connect; O_t o_Open; W_t o_Ws;
    HINTERNET WINAPI hk_Connect(HINTERNET s, LPCWSTR host, INTERNET_PORT port, DWORD_PTR ctx){
        if (host){
            std::wstring h(host);
            if (Hana::Config::LookupHost(h)){
                Hana::LogInfo("[WinHttpConnect] %ls:%u -> 127.0.0.1:3551", h.c_str(), port);
                return Track(o_Connect(s, L"127.0.0.1", 3551, ctx), true);
            }
        }
        return Track(o_Connect(s, host, port, ctx), false);
    }
    HINTERNET WINAPI hk_Open(HINTERNET c, LPCWSTR v, LPCWSTR p, LPCWSTR ver, LPCWSTR r, LPCWSTR* t, DWORD f){
        if (IsRedirected(c)){ f &= ~WINHTTP_FLAG_SECURE; }
        return o_Open(c, v, p, ver, r, t, f);
    }
    HINTERNET WINAPI hk_Ws(HINTERNET w, DWORD_PTR c){ return o_Ws(w, c); }
}
namespace Hana {
    void InstallWinHttpHooks(){
        HMODULE wh = GetModuleHandleW(L"winhttp.dll");
        if (!wh) wh = LoadLibraryW(L"winhttp.dll");
        if (!wh){ return; }
        MH_CreateHook(GetProcAddress(wh, "WinHttpConnect"), &hk_Connect, (void**)&o_Connect);
        MH_CreateHook(GetProcAddress(wh, "WinHttpOpenRequest"), &hk_Open, (void**)&o_Open);
        MH_CreateHook(GetProcAddress(wh, "WinHttpWebSocketCompleteUpgrade"), &hk_Ws, (void**)&o_Ws);
    }
}
