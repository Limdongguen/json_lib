#pragma once
#include "json.hpp"
#include <string>

struct Contact {
    int         id    = 0;
    std::string name;
    std::string email;

    json::Value to_json() const {
        json::Object obj;
        obj["id"]    = json::Value(id);
        obj["name"]  = json::Value(name);
        obj["email"] = json::Value(email);
        return json::Value(obj);
    }

    static Contact from_json(const json::Value& v) {
        Contact c;
        if (v.contains("id"))    c.id    = v.at("id").get_int();
        if (v.contains("name"))  c.name  = v.at("name").get_string();
        if (v.contains("email")) c.email = v.at("email").get_string();
        return c;
    }
};
