#include "../include/Histogram.hpp"
#include "../include/Exceptions.hpp"

void Histogram::build(
    IDictionary<Range, BucketStats>& dict,
    const std::vector<Person>& persons,
    double minVal,
    double maxVal,
    int numBins,
    std::function<double(const Person&)> criterion,
    std::function<double(const Person&)> statCriterion
) {
    if (numBins <= 0) {
        throw InvalidArgumentException("numBins must be greater than 0");
    }
    if (minVal >= maxVal) {
        throw InvalidArgumentException("minVal must be less than maxVal");
    }

    double step = (maxVal - minVal) / numBins;

    for (const auto& person : persons) {
        double val = criterion(person);

        if (val < minVal || val >= maxVal) {
            continue;
        }

        int binIndex = static_cast<int>((val - minVal) / step);
        
        Range r;
        r.low = minVal + binIndex * step;
        r.high = r.low + step;

        BucketStats stats;
        dict.find(r, stats);

        double statVal = statCriterion(person);

        stats.count++;
        stats.sum += statVal;
        if (statVal < stats.min_val) stats.min_val = statVal;
        if (statVal > stats.max_val) stats.max_val = statVal;

        dict.insert(r, stats);
    }
}

