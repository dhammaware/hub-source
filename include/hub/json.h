// SPDX-License-Identifier: MIT
// JSON tối giản cho tờ khai và trạng thái: object, array, chuỗi, số, true/false/null.
#pragma once
#include <map>
#include <memory>
#include <optional>
#include <string>
#include <vector>

namespace hub {

struct Json {
    enum class Type { Null, Bool, Number, String, Array, Object };
    Type type = Type::Null;
    bool b = false;
    double n = 0;
    std::string s;
    std::vector<Json> a;
    std::map<std::string, Json> o;

    const Json* get(const std::string& key) const;     // nullptr nếu không có hoặc không phải object
    std::string str(const std::string& key, std::string def = "") const;
};

// Trả về nullopt nếu chuỗi không phải JSON hợp lệ.
std::optional<Json> parseJson(const std::string& text);

} // namespace hub
