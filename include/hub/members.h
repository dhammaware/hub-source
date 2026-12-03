// SPDX-License-Identifier: MIT
// Đọc tờ khai thành viên (members/<mã>.json) theo quy ước của kho README.
#pragma once
#include <map>
#include <optional>
#include <string>
#include <vector>

namespace hub {

struct Member {
    std::string ma;              // mã thành viên, ASCII thường
    std::string ten;
    std::string moTa;
    std::string phienBan;
    std::string bieuTuong;
    std::string trangThai;       // đường dẫn tương đối trong thư mục trạng thái của người dùng
    std::map<std::string, std::vector<std::string>> lenh;   // tên mục -> mảng lệnh (exe, đối số...)
};

// Đọc tờ khai từ chuỗi JSON. Trả về nullopt nếu thiếu mã, mã sai quy ước, hoặc JSON hỏng.
std::optional<Member> parseMember(const std::string& json, const std::string& fileStem = "");

// Quét thư mục tờ khai; bỏ qua tệp hỏng để một thành viên lỗi không làm hỏng cả Hub.
std::vector<Member> scanMembers(const std::string& dir);

// Thư mục chung của hệ theo hệ điều hành (quy ước Chuẩn bị sẵn cho Hub, mục 1).
std::string membersDir();

// Mã thành viên hợp lệ: ASCII thường, chữ số, gạch ngang; không rỗng.
bool validMaCode(const std::string& ma);

} // namespace hub
