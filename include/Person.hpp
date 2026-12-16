#pragma once
#include <string>
#include <tuple>
#include <iostream>
#include <cstddef>

class Person {
public:
    std::size_t id;
    std::string firstName;
    std::string lastName;
    std::size_t birthYear;

    Person(std::size_t id, const std::string& first, const std::string& last, std::size_t year)
        : id(id), firstName(first), lastName(last), birthYear(year) {}

    bool operator<(const Person& other) const { return id < other.id; }
    bool operator==(const Person& other) const { return id == other.id; }

    friend std::ostream& operator<<(std::ostream& os, const Person& p) {
        os << "[" << p.id << "] " << p.lastName << " " << p.firstName << " (" << p.birthYear << ")";
        return os;
    }
};