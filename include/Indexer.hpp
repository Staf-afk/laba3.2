#pragma once
#include "Person.hpp"
#include "IDictionary.hpp"
#include <vector>
#include <functional>

template <typename K>
class Indexer {
public:
    static void build(
        IDictionary<K, std::vector<const Person*>>& index,
        const std::vector<Person>& persons,
        std::function<K(const Person&)> keyExtractor
    ) {
        for (const auto& person : persons) {
            K key = keyExtractor(person);
            
            std::vector<const Person*> bucket;
            index.find(key, bucket); 
            
            bucket.push_back(&person);
            
            index.insert(key, bucket);
        }
    }
};