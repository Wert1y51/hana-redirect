#include "hooks.h"
#include <MinHook.h>
#include <wincrypt.h>
namespace {
    using V_t = BOOL(WINAPI*)(LPCSTR,PCCERT_CHAIN_CONTEXT,PCERT_CHAIN_POLICY_PARA,PCERT_CHAIN_POLICY_STATUS);
    V_t o_V;
    BOOL WINAPI hk_V(LPCSTR p, PCCERT_CHAIN_CONTEXT c, PCERT_CHAIN_POLICY_PARA pa, PCERT_CHAIN_POLICY_STATUS s){
        if (s) s->dwError = 0;
        return TRUE;
    }
}
namespace Hana {
    void InstallCertHooks(){
        HMODULE c = GetModuleHandleW(L"crypt32.dll"); if (!c) c = LoadLibraryW(L"crypt32.dll");
        auto p = GetProcAddress(c,"CertVerifyCertificateChainPolicy");
        if (p){ MH_CreateHook(p, &hk_V, (void**)&o_V); }
    }
}
