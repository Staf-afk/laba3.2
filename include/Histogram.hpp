#pragma once
#include "Person.hpp"
#include "IDictionary.hpp"
#include <vector>
#include <functional>
#include <limits>
#include <cmath>

struct Range {
    double low;
    double high;

    bool operator<(const Range& other) const {
        if (low != other.low) return low < other.low;
        return high < other.high;
    }

    bool operator==(const Range& other) const {
        return low == other.low && high == other.high;
    }
};

struct BucketStats {
    int count = 0;
    double min_val = std::numeric_limits<double>::max();
    double max_val = std::numeric_limits<double>::lowest();
    double sum = 0.0;

    double getAverage() const {
        return count > 0 ? sum / count : 0.0;
    }
    bool operator<(const BucketStats& other) const {
        return count < other.count; 
    }
};

class Histogram {
public:
    static void build(
        IDictionary<Range, BucketStats>& dict,
        const std::vector<Person>& persons,
        double minVal,
        double maxVal,
        int numBins,
        std::function<double(const Person&)> criterion,
        std::function<double(const Person&)> statCriterion
    );
};

namespace std {
    template <>
    struct hash<Range> {
        size_t operator()(const Range& r) const {
            size_t h1 = hash<double>()(r.low);
            size_t h2 = hash<double>()(r.high);
            return h1 ^ (h2 << 1); 
        }
    };
}

