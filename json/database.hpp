#pragma once
#include "contact.hpp"
#include <vector>
#include <string>
#include <algorithm>
#include <iostream>

class Database {
    std::string          filepath_;
    std::vector<Contact> records_;
    int                  next_id_ = 1;

    // ── 내부 유틸리티 ─────────────────────────────────────────────────────
    static std::string to_lower(std::string s) {
        std::transform(s.begin(), s.end(), s.begin(),
                       [](unsigned char c) { return (char)std::tolower(c); });
        return s;
    }

    void load() {
        records_.clear();
        next_id_ = 1;
        try {
            json::Value root = json::load_file(filepath_);
            if (!root.is_array()) return;
            for (const auto& v : root.get_array()) {
                Contact c = Contact::from_json(v);
                records_.push_back(c);
                if (c.id >= next_id_) next_id_ = c.id + 1;
            }
        } catch (const std::exception& e) {
            std::cerr << "[경고] JSON 로드 오류: " << e.what() << "\n";
        }
    }

    void save() const {
        json::Array arr;
        for (const auto& c : records_)
            arr.push_back(c.to_json());
        json::save_file(filepath_, json::Value(arr));
    }

public:
    explicit Database(const std::string& filepath) : filepath_(filepath) { load(); }

    Database(const Database&)            = delete;
    Database& operator=(const Database&) = delete;

    // ── Create ────────────────────────────────────────────────────────────
    Contact create(const std::string& name, const std::string& phone,
                   const std::string& email, const std::string& memo) {
        Contact c;
        c.id    = next_id_++;
        c.name  = name;
        c.phone = phone;
        c.email = email;
        c.memo  = memo;
        records_.push_back(c);
        save();
        return c;
    }

    // ── Read ──────────────────────────────────────────────────────────────
    const std::vector<Contact>& read_all() const { return records_; }

    Contact* find_by_id(int id) {
        auto it = std::find_if(records_.begin(), records_.end(),
                               [id](const Contact& c) { return c.id == id; });
        return it != records_.end() ? &(*it) : nullptr;
    }

    const Contact* find_by_id(int id) const {
        auto it = std::find_if(records_.begin(), records_.end(),
                               [id](const Contact& c) { return c.id == id; });
        return it != records_.end() ? &(*it) : nullptr;
    }

    std::vector<Contact> search(const std::string& query) const {
        const std::string q = to_lower(query);
        std::vector<Contact> result;
        for (const auto& c : records_) {
            if (to_lower(c.name) .find(q) != std::string::npos ||
                to_lower(c.phone).find(q) != std::string::npos ||
                to_lower(c.email).find(q) != std::string::npos ||
                to_lower(c.memo) .find(q) != std::string::npos)
                result.push_back(c);
        }
        return result;
    }

    // ── Update ────────────────────────────────────────────────────────────
    bool update(int id, const Contact& updated) {
        Contact* c = find_by_id(id);
        if (!c) return false;
        c->name  = updated.name;
        c->phone = updated.phone;
        c->email = updated.email;
        c->memo  = updated.memo;
        save();
        return true;
    }

    // ── Delete ────────────────────────────────────────────────────────────
    bool remove(int id) {
        auto it = std::find_if(records_.begin(), records_.end(),
                               [id](const Contact& c) { return c.id == id; });
        if (it == records_.end()) return false;
        records_.erase(it);
        save();
        return true;
    }

    int  count()    const { return static_cast<int>(records_.size()); }
    bool is_empty() const { return records_.empty(); }
};
