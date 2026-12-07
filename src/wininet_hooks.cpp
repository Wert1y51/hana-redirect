#include "hooks.h"
#include "config.h"
#include <MinHook.h>
#include <wininet.h>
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
    using C_t = HINTERNET(WINAPI*)(HINTERNET,LPCWSTR,INTERNET_PORT,LPCWSTR,LPCWSTR,DWORD,DWORD,DWORD_PTR);
    using O_t = HINTERNET(WINAPI*)(HINTERNET,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR,LPCWSTR*,DWORD,DWORD_PTR);
    C_t o_C = nullptr; 
    O_t o_O = nullptr;
    
    HINTERNET WINAPI hk_C(HINTERNET h,LPCWSTR srv,INTERNET_PORT p,LPCWSTR u,LPCWSTR pw,DWORD svc,DWORD f,DWORD_PTR c){
        if (srv){ std::wstring s(srv); if (Hana::Config::LookupHost(s)){ return Track(o_C(h,L"127.0.0.1",3551,u,pw,svc,f,c), true); } }
        return Track(o_C(h,srv,p,u,pw,svc,f,c), false);
    }
    
    HINTERNET WINAPI hk_O(HINTERNET h,LPCWSTR v,LPCWSTR o,LPCWSTR ver,LPCWSTR r,LPCWSTR* t,DWORD f,DWORD_PTR c){
        if (IsRedirected(h)){ f &= ~INTERNET_FLAG_SECURE; }
        return o_O(h,v,o,ver,r,t,f,c);
    }
}

namespace Hana {
    void InstallWinInetHooks(){
        HMODULE wi = LoadLibraryW(L"wininet.dll"); 
        if (!wi){ return; }
        MH_CreateHook(GetProcAddress(wi,"InternetConnectW"), &hk_C, (void**)&o_C);
        MH_CreateHook(GetProcAddress(wi,"HttpOpenRequestW"), &hk_O, (void**)&o_O);
    }
}
