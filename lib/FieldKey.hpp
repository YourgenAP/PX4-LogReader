#pragma once

#include <string>
#include <cstdint>
#include <tuple>

struct FieldKey {
    std::string name;
    std::uint8_t id{};
    std::string field;

    friend bool operator==(const FieldKey& left, const FieldKey& right) {
        return std::tie(left.name, left.id, left.field) == std::tie(right.name, right.id, right.field);
    }
    friend bool operator<(const FieldKey& left, const FieldKey& right) {
        return std::tie(left.name, left.id, left.field) < std::tie(right.name, right.id, right.field);
    }
};
