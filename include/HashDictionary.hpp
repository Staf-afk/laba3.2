#pragma once
#include "IDictionary.hpp"
#include <unordered_map>

template <typename K, typename V>
class HashDictionary : public IDictionary<K, V> {
private:
    std::unordered_map<K, V> map_;

public:
    void insert(const K& key, const V& value) override {
        map_[key] = value;
    }

    bool find(const K& key, V& outValue) const override {
        auto it = map_.find(key);
        if (it != map_.end()) {
            outValue = it->second;
            return true;
        }
        return false;
    }

    bool contains(const K& key) const override {
        return map_.find(key) != map_.end();
    }

    bool remove(const K& key) override {
        return map_.erase(key) > 0;
    }

    std::vector<std::pair<K, V>> rangeQuery(const K& low, const K& high) const override {
        std::vector<std::pair<K, V>> result;
        for (const auto& pair : map_) {
            if (!(pair.first < low) && !(high < pair.first)) {
                result.push_back(pair);
            }
        }
        return result;
    }

    std::size_t size() const override {
        return map_.size();
    }

    void clear() override {
        map_.clear();
    }
};
