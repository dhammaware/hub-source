// SPDX-License-Identifier: MIT
// Trạng thái của thành viên: trang-thai/<mã>.json trong thư mục người dùng (README, mục Trạng thái).
#pragma once
#include <optional>
#include <string>

namespace hub {

struct Status {
    std::string ma;
    std::string muc;    // ví dụ: tot, can-xem, nong (Sampajañña); vi, pa, en, xung-đột (bộ gõ)
    std::string loi;    // câu nói ngắn cho người dùng
    std::string gio;    // thời điểm ghi, UTC, ISO 8601
};

std::optional<Status> parseStatus(const std::string& json);

// Thư mục trạng thái của người dùng (cùng quy ước với các thành viên).
std::string statusDir();

// Đọc trạng thái của một thành viên; nullopt nếu chưa có hoặc hỏng.
std::optional<Status> readStatus(const std::string& dir, const std::string& ma);

} // namespace hub
