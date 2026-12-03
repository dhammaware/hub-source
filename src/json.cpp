// SPDX-License-Identifier: MIT
#include "hub/json.h"
#include <cctype>
#include <cstdlib>

namespace hub {

const Json* Json::get(const std::string& key) const {
    if (type != Type::Object) return nullptr;
    auto it = o.find(key);
    return it == o.end() ? nullptr : &it->second;
}

std::string Json::str(const std::string& key, std::string def) const {
    const Json* v = get(key);
    return (v && v->type == Type::String) ? v->s : def;
}

namespace {

struct Parser {
    const std::string& t;
    size_t i = 0;
    bool ok = true;

    void ws() { while (i < t.size() && std::isspace(static_cast<unsigned char>(t[i]))) ++i; }
    bool lit(const char* w) {
        size_t n = std::char_traits<char>::length(w);
        if (t.compare(i, n, w) == 0) { i += n; return true; }
        return false;
    }
    static void putUtf8(std::string& out, unsigned cp) {
        if (cp < 0x80) out += char(cp);
        else if (cp < 0x800) { out += char(0xC0 | (cp >> 6)); out += char(0x80 | (cp & 0x3F)); }
        else if (cp < 0x10000) { out += char(0xE0 | (cp >> 12)); out += char(0x80 | ((cp >> 6) & 0x3F)); out += char(0x80 | (cp & 0x3F)); }
        else { out += char(0xF0 | (cp >> 18)); out += char(0x80 | ((cp >> 12) & 0x3F)); out += char(0x80 | ((cp >> 6) & 0x3F)); out += char(0x80 | (cp & 0x3F)); }
    }
    bool hex4(unsigned& v) {
        if (i + 4 > t.size()) return false;
        v = 0;
        for (int k = 0; k < 4; ++k) {
            char c = t[i++];
            v <<= 4;
            if (c >= '0' && c <= '9') v |= c - '0';
            else if (c >= 'a' && c <= 'f') v |= c - 'a' + 10;
            else if (c >= 'A' && c <= 'F') v |= c - 'A' + 10;
            else return false;
        }
        return true;
    }
    bool string(std::string& out) {
        if (i >= t.size() || t[i] != '"') return false;
        ++i;
        while (i < t.size()) {
            char c = t[i++];
            if (c == '"') return true;
            if (c != '\\') { out += c; continue; }
            if (i >= t.size()) return false;
            char e = t[i++];
            switch (e) {
            case '"': out += '"'; break;
            case '\\': out += '\\'; break;
            case '/': out += '/'; break;
            case 'b': out += '\b'; break;
            case 'f': out += '\f'; break;
            case 'n': out += '\n'; break;
            case 'r': out += '\r'; break;
            case 't': out += '\t'; break;
            case 'u': {
                unsigned cp;
                if (!hex4(cp)) return false;
                if (cp >= 0xD800 && cp < 0xDC00 && i + 6 <= t.size() && t[i] == '\\' && t[i + 1] == 'u') {
                    i += 2;
                    unsigned lo;
                    if (!hex4(lo)) return false;
                    cp = 0x10000 + ((cp - 0xD800) << 10) + (lo - 0xDC00);
                }
                putUtf8(out, cp);
                break;
            }
            default: return false;
            }
        }
        return false;
    }
    bool value(Json& v, int depth) {
        if (depth > 64) return false;
        ws();
        if (i >= t.size()) return false;
        char c = t[i];
        if (c == '{') {
            ++i; v.type = Json::Type::Object; ws();
            if (i < t.size() && t[i] == '}') { ++i; return true; }
            for (;;) {
                ws();
                std::string key;
                if (!string(key)) return false;
                ws();
                if (i >= t.size() || t[i++] != ':') return false;
                Json child;
                if (!value(child, depth + 1)) return false;
                v.o.emplace(std::move(key), std::move(child));
                ws();
                if (i < t.size() && t[i] == ',') { ++i; continue; }
                if (i < t.size() && t[i] == '}') { ++i; return true; }
                return false;
            }
        }
        if (c == '[') {
            ++i; v.type = Json::Type::Array; ws();
            if (i < t.size() && t[i] == ']') { ++i; return true; }
            for (;;) {
                Json child;
                if (!value(child, depth + 1)) return false;
                v.a.push_back(std::move(child));
                ws();
                if (i < t.size() && t[i] == ',') { ++i; continue; }
                if (i < t.size() && t[i] == ']') { ++i; return true; }
                return false;
            }
        }
        if (c == '"') { v.type = Json::Type::String; return string(v.s); }
        if (lit("true")) { v.type = Json::Type::Bool; v.b = true; return true; }
        if (lit("false")) { v.type = Json::Type::Bool; v.b = false; return true; }
        if (lit("null")) { v.type = Json::Type::Null; return true; }
        if (c == '-' || std::isdigit(static_cast<unsigned char>(c))) {
            size_t st = i;
            if (t[i] == '-') ++i;
            while (i < t.size() && (std::isdigit(static_cast<unsigned char>(t[i])) || t[i] == '.' || t[i] == 'e' || t[i] == 'E' || t[i] == '+' || t[i] == '-')) ++i;
            v.type = Json::Type::Number;
            v.n = std::strtod(t.substr(st, i - st).c_str(), nullptr);
            return true;
        }
        return false;
    }
};

} // namespace

std::optional<Json> parseJson(const std::string& text) {
    Parser p{text};
    Json root;
    if (!p.value(root, 0)) return std::nullopt;
    p.ws();
    if (p.i != text.size()) return std::nullopt;
    return root;
}

} // namespace hub
