#include "config.h"
#include "log.h"
#include <nlohmann/json.hpp>
#include <fstream>
#include <vector>
#include <algorithm>
#include <cwctype>
using json = nlohmann::json;
namespace {
    std::vector<std::wstring> g_redirectHosts, g_redirectWild, g_passthrough;
    std::wstring g_targetHost = L"127.0.0.1";
    unsigned short g_targetPort = 3551;
    std::wstring Lower(std::wstring s){ std::transform(s.begin(),s.end(),s.begin(),[](wchar_t c){return (wchar_t)std::towlower(c);}); return s; }
    bool MatchWild(const std::wstring& h, const std::wstring& p){
        auto pos = p.find(L"*"); if (pos==std::wstring::npos) return h==p;
        auto suf = p.substr(pos+1);
        return h.size()>=suf.size() && h.compare(h.size()-suf.size(), suf.size(), suf)==0;
    }
}
namespace Hana {
    std::optional<std::wstring> Config::LookupHost(const std::wstring& host){
        std::wstring h = Lower(host);
        auto c = h.find(L':'); if (c!=std::wstring::npos) h = h.substr(0,c);
        for (auto& e : g_redirectHosts) if (h==e) return g_targetHost;
        for (auto& p : g_redirectWild)  if (MatchWild(h,p)) return g_targetHost;
        return std::nullopt;
    }
    bool Config::IsPassthrough(const std::wstring& host){
        std::wstring h = Lower(host);
        for (auto& p : g_passthrough) if (MatchWild(h,p) || h==p) return true;
        return false;
    }
    bool Config::IsRedirectedCertHost(const std::wstring& host){ return LookupHost(host).has_value(); }
    bool Config::Load(const std::wstring& p){
        std::ifstream f(p); if (!f){ LogErr("config: cannot open %ls", p.c_str()); return false; }
        try {
            json j; f >> j;
            std::string listen = j.value("listen","127.0.0.1");
            g_targetHost = std::wstring(listen.begin(), listen.end());
            g_targetPort = (unsigned short)j.value("port",3551);
            for (auto& kv : j["hosts"].items()){
                std::string k = kv.key(); std::wstring wk(k.begin(), k.end());
                if (!wk.empty() && wk[0]==L'*') g_redirectWild.push_back(Lower(wk));
                else g_redirectHosts.push_back(Lower(wk));
            }
            for (auto& v : j["passthrough"]){ std::string s = v.get<std::string>(); g_passthrough.push_back(Lower(std::wstring(s.begin(),s.end()))); }
            return true;
        } catch (std::exception& e){ LogErr("config parse: %s", e.what()); return false; }
    }
}
