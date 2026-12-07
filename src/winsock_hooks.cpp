#include "hooks.h"
#include <winsock2.h>
#include <ws2tcpip.h>
#include <MinHook.h>

namespace {
    using C_t = int(WSAAPI*)(SOCKET, const sockaddr*, int);
    C_t o_C = nullptr;

    int WSAAPI hk_C(SOCKET s, const sockaddr* n, int l) {
        return o_C(s, n, l);
    }
}

namespace Hana {
    void InstallWinsockHooks() {
        HMODULE ws = GetModuleHandleW(L"ws2_32.dll");
        if (ws) {
            MH_CreateHook(GetProcAddress(ws, "connect"), &hk_C, (void**)&o_C);
        }
    }
}
