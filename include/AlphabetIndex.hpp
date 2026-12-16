#pragma once
#include "IDictionary.hpp"
#include <string>
#include <vector>
#include <sstream>

class AlphabetIndex {
public:
    static void build(
        IDictionary<std::string, std::vector<int>>& dict,
        const std::string& text,
        int pageSize
    );
};

