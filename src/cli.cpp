// SPDX-License-Identifier: MIT
// Công cụ dòng lệnh để kiểm lõi: hub-cli [thư-mục-tờ-khai]
#include "hub/members.h"
#include "hub/status.h"
#include <cstdio>
#include <string>

int main(int argc, char** argv) {
    std::string dir = argc > 1 ? argv[1] : hub::membersDir();
    auto members = hub::scanMembers(dir);
    std::printf("Thư mục: %s\n", dir.c_str());
    if (members.empty()) std::printf("(không có thành viên)\n");
    for (const auto& m : members) {
        std::printf("- %s (%s) %s\n", m.ten.c_str(), m.ma.c_str(), m.phienBan.c_str());
        for (const auto& [name, argv2] : m.lenh) std::printf("    lệnh %s: %s\n", name.c_str(), argv2.front().c_str());
        if (!m.trangThai.empty()) {
            if (auto st = hub::readStatus(hub::statusDir(), m.ma))
                std::printf("    trạng thái: %s (%s)\n", st->muc.c_str(), st->loi.c_str());
        }
    }
    return 0;
}
