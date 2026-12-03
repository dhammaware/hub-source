// SPDX-License-Identifier: MIT
#include "hub/status.h"
#include "hub/json.h"
#include <cstdlib>
#include <fstream>
#include <sstream>

namespace hub {

std::optional<Status> parseStatus(const std::string& text) {
    auto root = parseJson(text);
    if (!root || root->type != Json::Type::Object) return std::nullopt;
    Status s;
    s.ma = root->str("ma");
    s.muc = root->str("muc");
    s.loi = root->str("loi");
    s.gio = root->str("gio");
    if (s.ma.empty() || s.muc.empty()) return std::nullopt;
    return s;
}

std::string statusDir() {
#if defined(_WIN32)
    const char* la = std::getenv("LOCALAPPDATA");
    return std::string(la ? la : "") + "\\DhammaWare\\trang-thai";
#elif defined(__APPLE__)
    const char* home = std::getenv("HOME");
    return std::string(home ? home : "") + "/Library/Application Support/DhammaWare/trang-thai";
#else
    const char* x = std::getenv("XDG_STATE_HOME");
    const char* home = std::getenv("HOME");
    std::string base = (x && *x) ? x : std::string(home ? home : "") + "/.local/state";
    return base + "/dhammaware/trang-thai";
#endif
}

std::optional<Status> readStatus(const std::string& dir, const std::string& ma) {
    std::ifstream in(dir + "/" + ma + ".json", std::ios::binary);
    if (!in) return std::nullopt;
    std::stringstream ss;
    ss << in.rdbuf();
    return parseStatus(ss.str());
}

} // namespace hub
