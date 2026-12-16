#pragma once
#include <vector>
#include <utility>

template <typename K, typename V>
class IDictionary {
public:
    virtual ~IDictionary() = default;

    virtual void insert(const K& key, const V& value) = 0;
    
    virtual bool find(const K& key, V& outValue) const = 0;
    
    virtual bool contains(const K& key) const = 0;
    
    virtual bool remove(const K& key) = 0;
    
    virtual std::vector<std::pair<K, V>> rangeQuery(const K& low, const K& high) const = 0;
    
    virtual std::size_t size() const = 0;
    
    virtual void clear() = 0;
};
