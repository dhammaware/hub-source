// SPDX-License-Identifier: MIT
#include "hub/members.h"
#include "hub/json.h"
#include <cstdlib>
#include <filesystem>
#include <fstream>
#include <sstream>

namespace fs = std::filesystem;

namespace hub {

bool validMaCode(const std::string& ma) {
    if (ma.empty()) return false;
    for (char c : ma) {
        bool ok = (c >= 'a' && c <= 'z') || (c >= '0' && c <= '9') || c == '-';
        if (!ok) return false;
    }
    return true;
}

std::optional<Member> parseMember(const std::string& text, const std::string& fileStem) {
    auto root = parseJson(text);
    if (!root || root->type != Json::Type::Object) return std::nullopt;

    Member m;
    m.ma = root->str("ma");
    if (!validMaCode(m.ma)) return std::nullopt;
    // Tên tệp phải trùng mã (quy ước: members/<mã>.json).
    if (!fileStem.empty() && fileStem != m.ma) return std::nullopt;

    m.ten = root->str("ten", m.ma);
    m.moTa = root->str("mo_ta");
    m.phienBan = root->str("phien_ban");
    m.bieuTuong = root->str("bieu_tuong");
    m.trangThai = root->str("trang_thai");

    if (const Json* l = root->get("lenh"); l && l->type == Json::Type::Object) {
        for (const auto& [name, arr] : l->o) {
            if (arr.type != Json::Type::Array) continue;
            std::vector<std::string> argv;
            bool allStr = true;
            for (const auto& x : arr.a) {
                if (x.type != Json::Type::String) { allStr = false; break; }
                argv.push_back(x.s);
            }
            if (allStr && !argv.empty()) m.lenh.emplace(name, std::move(argv));
        }
    }
    return m;
}

std::vector<Member> scanMembers(const std::string& dir) {
    std::vector<Member> out;
    std::error_code ec;
    if (!fs::is_directory(dir, ec)) return out;
    for (const auto& e : fs::directory_iterator(dir, ec)) {
        if (e.path().extension() != ".json") continue;
        std::ifstream in(e.path(), std::ios::binary);
        if (!in) continue;
        std::stringstream ss;
        ss << in.rdbuf();
        if (auto m = parseMember(ss.str(), e.path().stem().string())) out.push_back(std::move(*m));
    }
    return out;
}

std::string membersDir() {
#if defined(_WIN32)
    const char* pd = std::getenv("ProgramData");
    return std::string(pd ? pd : "C:\\ProgramData") + "\\DhammaWare\\members";
#elif defined(__APPLE__)
    return "/Library/Application Support/DhammaWare/members";
#else
    return "/usr/share/dhammaware/members";
#endif
}

} // namespace hub
