// SPDX-License-Identifier: MIT
#include "hub/members.h"
#include "hub/status.h"
#include <cstdio>

static int fails = 0;
#define CHECK(c) do { if (!(c)) { ++fails; std::printf("FAIL %s:%d %s\n", __FILE__, __LINE__, #c); } } while (0)

static const char* kSampajanna = R"({
  "ma": "sampajanna",
  "ten": "Sampajañña",
  "mo_ta": "Sức khoẻ máy",
  "phien_ban": "0.1.0",
  "bieu_tuong": "sampajanna",
  "trang_thai": "trang-thai/sampajanna.json",
  "lenh": {
    "tong-quan": ["/opt/s/sampajanna", "--trang", "tong-quan"],
    "ung-dung": ["/opt/s/sampajanna", "--trang", "ung-dung"],
    "hong": 5
  }
})";

int main() {
    auto m = hub::parseMember(kSampajanna, "sampajanna");
    CHECK(m.has_value());
    if (m) {
        CHECK(m->ma == "sampajanna");
        CHECK(m->ten == "Sampajañña");                 // UTF-8 giữ nguyên
        CHECK(m->lenh.count("tong-quan") == 1);
        CHECK(m->lenh.count("hong") == 0);             // mục sai kiểu bị bỏ, không làm hỏng cả tờ khai
        CHECK(m->lenh.at("ung-dung").size() == 3);
    }
    CHECK(!hub::parseMember(kSampajanna, "dhammakey").has_value());          // tên tệp khác mã
    CHECK(!hub::parseMember(R"({"ma": "Sampajanna"})").has_value());         // mã không phải chữ thường
    CHECK(!hub::parseMember(R"({"ma": "a b"})").has_value());
    CHECK(!hub::parseMember("{ không phải json").has_value());
    CHECK(!hub::parseMember("[1,2]").has_value());

    auto s = hub::parseStatus(R"({"ma": "sampajanna", "muc": "can-xem", "loi": "Pin yếu", "gio": "2026-12-03T02:00:00Z"})");
    CHECK(s.has_value());
    if (s) CHECK(s->muc == "can-xem");
    CHECK(!hub::parseStatus(R"({"ma": "x"})").has_value());

    CHECK(hub::scanMembers("/nonexistent-hub-dir").empty());

    std::printf(fails ? "hub-tests: %d lỗi\n" : "hub-tests: đạt hết\n", fails);
    return fails ? 1 : 0;
}
