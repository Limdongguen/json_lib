#pragma once
#include <string>
#include <vector>
#include <map>
#include <variant>
#include <stdexcept>
#include <sstream>
#include <iomanip>
#include <fstream>

namespace json {

class Value;
using Object = std::map<std::string, Value>;
using Array  = std::vector<Value>;

// ---- Value ----------------------------------------------------------------

class Value {
public:
    using Variant = std::variant<std::monostate, bool, double, std::string, Array, Object>;

    Value()                  : v_(std::monostate{}) {}
    explicit Value(bool b)   : v_(b) {}
    Value(int i)             : v_((double)i) {}
    Value(double d)          : v_(d) {}
    Value(const char* s)     : v_(std::string(s)) {}
    Value(std::string s)     : v_(std::move(s)) {}
    Value(Array a)           : v_(std::move(a)) {}
    Value(Object o)          : v_(std::move(o)) {}

    bool is_null()   const { return std::holds_alternative<std::monostate>(v_); }
    bool is_bool()   const { return std::holds_alternative<bool>(v_); }
    bool is_number() const { return std::holds_alternative<double>(v_); }
    bool is_string() const { return std::holds_alternative<std::string>(v_); }
    bool is_array()  const { return std::holds_alternative<Array>(v_); }
    bool is_object() const { return std::holds_alternative<Object>(v_); }

    bool               get_bool()   const { return std::get<bool>(v_); }
    double             get_number() const { return std::get<double>(v_); }
    int                get_int()    const { return static_cast<int>(std::get<double>(v_)); }
    const std::string& get_string() const { return std::get<std::string>(v_); }
    const Array&       get_array()  const { return std::get<Array>(v_); }
    const Object&      get_object() const { return std::get<Object>(v_); }
    Array&             get_array()        { return std::get<Array>(v_); }
    Object&            get_object()       { return std::get<Object>(v_); }

    const Value& at(const std::string& key) const { return get_object().at(key); }

    bool contains(const std::string& key) const {
        return is_object() && get_object().count(key) > 0;
    }

    std::string dump(int indent = 0, int step = 2) const;

private:
    Variant v_;
};

// ---- Serializer -----------------------------------------------------------

namespace detail {
inline std::string detail::escape_str(const std::string& s) {
    std::string r;
    for (unsigned char c : s) {
        switch (c) {
            case '"':  r += "\\\""; break;
            case '\\': r += "\\\\"; break;
            case '\n': r += "\\n";  break;
            case '\r': r += "\\r";  break;
            case '\t': r += "\\t";  break;
            default:   r += (char)c;
        }
    }
    return r;
}
} // namespace detail

inline std::string Value::dump(int indent, int step) const {
    const std::string pad(indent, ' ');
    const std::string ipad(indent + step, ' ');

    if (is_null())   return "null";
    if (is_bool())   return get_bool() ? "true" : "false";
    if (is_number()) {
        double d = get_number();
        long long ll = static_cast<long long>(d);
        if (d == (double)ll) return std::to_string(ll);
        std::ostringstream ss;
        ss << std::setprecision(15) << d;
        return ss.str();
    }
    if (is_string()) return "\"" + detail::escape_str(get_string()) + "\"";

    if (is_array()) {
        const auto& arr = get_array();
        if (arr.empty()) return "[]";
        std::ostringstream ss;
        ss << "[\n";
        for (size_t i = 0; i < arr.size(); ++i) {
            ss << ipad << arr[i].dump(indent + step, step);
            if (i + 1 < arr.size()) ss << ",";
            ss << "\n";
        }
        ss << pad << "]";
        return ss.str();
    }

    if (is_object()) {
        const auto& obj = get_object();
        if (obj.empty()) return "{}";
        std::ostringstream ss;
        ss << "{\n";
        size_t i = 0;
        for (const auto& [k, val] : obj) {
            ss << ipad << "\"" << detail::escape_str(k) << "\": " << val.dump(indent + step, step);
            if (++i < obj.size()) ss << ",";
            ss << "\n";
        }
        ss << pad << "}";
        return ss.str();
    }
    return "null";
}

// ---- Parser ---------------------------------------------------------------

class Parser {
    const std::string& src_;
    size_t pos_ = 0;

    void skip_ws() {
        while (pos_ < src_.size() &&
               (src_[pos_] == ' ' || src_[pos_] == '\t' ||
                src_[pos_] == '\n' || src_[pos_] == '\r'))
            ++pos_;
    }

    // Returns the next non-whitespace character (does NOT consume it)
    char cur() { skip_ws(); return pos_ < src_.size() ? src_[pos_] : '\0'; }

    // Consumes the current character without skipping whitespace
    char consume() { return pos_ < src_.size() ? src_[pos_++] : '\0'; }

    void expect(char c) {
        skip_ws();
        if (pos_ >= src_.size() || src_[pos_] != c)
            throw std::runtime_error(
                std::string("JSON parse error: expected '") + c +
                "' at pos " + std::to_string(pos_));
        ++pos_;
    }

    std::string parse_string() {
        expect('"');
        std::string r;
        while (pos_ < src_.size() && src_[pos_] != '"') {
            if (src_[pos_] == '\\') {
                ++pos_;
                if (pos_ >= src_.size()) break;
                switch (src_[pos_++]) {
                    case '"':  r += '"';  break;
                    case '\\': r += '\\'; break;
                    case '/':  r += '/';  break;
                    case 'n':  r += '\n'; break;
                    case 'r':  r += '\r'; break;
                    case 't':  r += '\t'; break;
                    case 'b':  r += '\b'; break;
                    case 'f':  r += '\f'; break;
                    default: break;
                }
            } else {
                r += src_[pos_++];
            }
        }
        expect('"');
        return r;
    }

    Value parse_value() {
        char c = cur();
        if (c == '"') return Value(parse_string());
        if (c == '{') return parse_object();
        if (c == '[') return parse_array();
        if (c == 't') { pos_ += 4; return Value(true); }
        if (c == 'f') { pos_ += 5; return Value(false); }
        if (c == 'n') { pos_ += 4; return Value(); }
        // number
        skip_ws();
        size_t start = pos_;
        if (pos_ < src_.size() && src_[pos_] == '-') ++pos_;
        while (pos_ < src_.size() && std::isdigit((unsigned char)src_[pos_])) ++pos_;
        if (pos_ < src_.size() && src_[pos_] == '.') {
            ++pos_;
            while (pos_ < src_.size() && std::isdigit((unsigned char)src_[pos_])) ++pos_;
        }
        if (pos_ < src_.size() && (src_[pos_] == 'e' || src_[pos_] == 'E')) {
            ++pos_;
            if (pos_ < src_.size() && (src_[pos_] == '+' || src_[pos_] == '-')) ++pos_;
            while (pos_ < src_.size() && std::isdigit((unsigned char)src_[pos_])) ++pos_;
        }
        if (start == pos_)
            throw std::runtime_error("JSON parse error: unexpected character");
        return Value(std::stod(src_.substr(start, pos_ - start)));
    }

    Value parse_object() {
        expect('{');
        Object obj;
        if (cur() == '}') { consume(); return Value(obj); }
        while (true) {
            std::string key = parse_string();
            expect(':');
            obj[key] = parse_value();
            if (cur() == ',') { consume(); continue; }
            break;
        }
        expect('}');
        return Value(obj);
    }

    Value parse_array() {
        expect('[');
        Array arr;
        if (cur() == ']') { consume(); return Value(arr); }
        while (true) {
            arr.push_back(parse_value());
            if (cur() == ',') { consume(); continue; }
            break;
        }
        expect(']');
        return Value(arr);
    }

public:
    explicit Parser(const std::string& src) : src_(src) {}
    Value parse() { return parse_value(); }
};

inline Value parse(const std::string& s) { return Parser(s).parse(); }

inline Value load_file(const std::string& path) {
    std::ifstream f(path);
    if (!f.is_open()) return Value(Array{});
    std::string content((std::istreambuf_iterator<char>(f)),
                         std::istreambuf_iterator<char>());
    if (content.empty()) return Value(Array{});
    return parse(content);
}

inline void save_file(const std::string& path, const Value& v) {
    std::ofstream f(path);
    if (!f.is_open())
        throw std::runtime_error("파일을 열 수 없습니다: " + path);
    f << v.dump();
}

} // namespace json
