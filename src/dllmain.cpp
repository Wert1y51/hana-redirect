#include <windows.h>
#include <MinHook.h>
#include "hooks.h"
#include "config.h"
#include "log.h"
#include <windows.h>
#include <string>
#include <shlwapi.h>
#pragma comment(lib,"shlwapi.lib")
static std::wstring ExeDir(){ wchar_t b[MAX_PATH]; GetModuleFileNameW(nullptr,b,MAX_PATH); PathRemoveFileSpecW(b); return b; }
static DWORD WINAPI Init(LPVOID){
    std::wstring dir = ExeDir();
    Hana::LogInit(dir + L"\\HanaRedirect.log");
    Hana::LogInfo("=== HanaRedirect attached pid=%u ===", GetCurrentProcessId());
    if (!Hana::Config::Load(dir + L"\\HanaRedirect.json")){ return 0; }
    if (MH_Initialize() != MH_OK){ return 0; }
    Hana::InstallWinHttpHooks();
    Hana::InstallWinInetHooks();
    Hana::InstallWinsockHooks();
    Hana::InstallCertHooks();
    MH_EnableHook(MH_ALL_HOOKS);
    return 0;
}
BOOL APIENTRY DllMain(HMODULE h, DWORD r, LPVOID){
    if (r == DLL_PROCESS_ATTACH){ DisableThreadLibraryCalls(h); CreateThread(nullptr,0,Init,nullptr,0,nullptr); }
    return TRUE;
}
