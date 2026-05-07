#pragma once
#include "json.hpp"
#include <string>

struct Contact {
    int         id    = 0;
    std::string name;
    std::string phone;
    std::string email;
    std::string memo;

    json::Value to_json() const {
        json::Object obj;
        obj["id"]    = json::Value(id);
        obj["name"]  = json::Value(name);
        obj["phone"] = json::Value(phone);
        obj["email"] = json::Value(email);
        obj["memo"]  = json::Value(memo);
        return json::Value(obj);
    }

    static Contact from_json(const json::Value& v) {
        Contact c;
        if (v.contains("id"))    c.id    = v.at("id").get_int();
        if (v.contains("name"))  c.name  = v.at("name").get_string();
        if (v.contains("phone")) c.phone = v.at("phone").get_string();
        if (v.contains("email")) c.email = v.at("email").get_string();
        if (v.contains("memo"))  c.memo  = v.at("memo").get_string();
        return c;
    }
};
