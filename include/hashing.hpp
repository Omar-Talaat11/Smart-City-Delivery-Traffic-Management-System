#ifndef HASH_TABLE_HPP
#define HASH_TABLE_HPP

#include <vector>
#include <list>
#include <stdexcept>
#include <iostream>

template<typename K, typename V>
class HashTable {
private:
    std::vector<std::list<std::pair<K, V>>> table;
    size_t (*hashFunc)(const K&);

    size_t getHash(const K& key) const {
        return static_cast<size_t>(hashFunc(key)) % table.size();
    }

public:
    explicit HashTable(int size, size_t (*hf)(const K&))
        : table(size), hashFunc(hf) {}

    void insert(const K& key, const V& val) {
        size_t idx = getHash(key);
        for (auto& p : table[idx]) {
            if (p.first == key) {
                p.second = val;  // overwrite existing
                return;
            }
        }
        table[idx].push_back({key, val});
    }

    V& search(const K& key) {
        size_t idx = getHash(key);
        for (auto& p : table[idx]) {
            if (p.first == key)
                return p.second;
        }
        throw std::runtime_error("Key not found in HashTable");
    }

    const V& search(const K& key) const {
        size_t idx = getHash(key);
        for (const auto& p : table[idx]) {
            if (p.first == key)
                return p.second;
        }
        throw std::runtime_error("Key doesn't exist in HashTable");
    }

    void erase(const K& key) {
        size_t idx = getHash(key);
        for (auto it = table[idx].begin(); it != table[idx].end(); ++it) {
            if (it->first == key) {
                table[idx].erase(it);
                return;
            }
        }
        throw std::runtime_error("Key doesn't exist in HashTable");
    }
};

#endif // HASH_TABLE_HPP
