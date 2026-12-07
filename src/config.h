#pragma once
#include <string>
#include <optional>
namespace Hana {
    struct Config {
        static std::optional<std::wstring> LookupHost(const std::wstring& host);
        static bool IsPassthrough(const std::wstring& host);
        static bool IsRedirectedCertHost(const std::wstring& host);
        static bool Load(const std::wstring& jsonPath);
    };
}
