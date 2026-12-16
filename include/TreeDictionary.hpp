#pragma once
#include "IDictionary.hpp"
#include "BinaryTree.hpp"
#include <utility>
#include <vector>

template <typename K, typename V>
class TreeDictionary : public IDictionary<K, V> {
private:
    BinaryTree<std::pair<K, V>> tree_;

    void rangeQueryImpl(const Node<std::pair<K, V>>* node, const K& low, const K& high, 
                        std::vector<std::pair<K, V>>& result) const {
        if (!node) return;

        const K& currentKey = node->value.first;

        if (low < currentKey) {
            rangeQueryImpl(node->left, low, high, result);
        }

        if (!(currentKey < low) && !(high < currentKey)) {
            result.push_back(node->value);
        }

        if (currentKey < high) {
            rangeQueryImpl(node->right, low, high, result);
        }
    }

public:
    void insert(const K& key, const V& value) override {
        Node<std::pair<K, V>>* curr = tree_.root();
        while (curr) {
            if (curr->value.first == key) {
                curr->value.second = value;
                return;
            }
            if (key < curr->value.first) curr = curr->left;
            else curr = curr->right;
        }
        tree_.insertNode({key, value});
    }

    bool find(const K& key, V& outValue) const override {
        const Node<std::pair<K, V>>* curr = tree_.root();
        while (curr) {
            if (curr->value.first == key) {
                outValue = curr->value.second;
                return true;
            }
            if (key < curr->value.first) curr = curr->left;
            else curr = curr->right;
        }
        return false;
    }

    bool contains(const K& key) const override {
        V dummy;
        return find(key, dummy);
    }

    bool remove(const K& key) override {
        V val;
        if (find(key, val)) {
            return tree_.remove({key, val});
        }
        return false;
    }

    std::vector<std::pair<K, V>> rangeQuery(const K& low, const K& high) const override {
        std::vector<std::pair<K, V>> result;
        rangeQueryImpl(tree_.root(), low, high, result);
        return result;
    }

    std::size_t size() const override {
        return tree_.size();
    }

    void clear() override {
        tree_.clear();
    }
};

