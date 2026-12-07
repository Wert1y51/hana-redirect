#pragma once
#include <windows.h>
namespace Hana {
    void InstallWinHttpHooks();
    void InstallWinInetHooks();
    void InstallWinsockHooks();
    void InstallCertHooks();
}
