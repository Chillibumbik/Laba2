#pragma once

#include "ICache.hpp"
#include "HashTable.hpp"
#include <iostream>

template<typename Key, typename Value>
class HTCache: public ICache<Key, Value> {
private:
    size_t capacity;
    HashTable<Key, std::vector<std::pair<Key, Value>>::iterator> table;
    std::list<std::pair<Key, Value>> usageOrder;

public:
    HTCache(int cap);
    Value Get(const Key& key) override;
    void Put(const Key& key, const Value& value) override;
    bool Contains(const Key& key) const override;
    void PrintCache() const override;
    friend std::ostream& operator<<(std::ostream& os, const AlphabetIndex<K, V>& ai);
};

template<typename Key, typename Value>
HTCache<Key, Value>::HTCache(int cap)
    : capacity(cap), hashTable(cap * 2) {}

template<typename Key, typename Value>
Value HTCache<Key, Value>::Get(const Key& key) {
    if (!table.Contains(key)) {
        throw std::runtime_error("Cache miss");
    }

    usageOrder.splice(usageOrder.begin(), usageOrder, table[key]);
    return table[key]->second;
}

template<typename Key, typename Value>
void HTCache<Key, Value>::Put(const Key& key, const Value& value) {
    if (table.Contains(key)) {
        table[key]->second = value;
        usageOrder.splice(usageOrder.begin(), usageOrder, table[key]);
        return;
    }

    if (usageOrder.size() >= capacity) {
        auto lru = usageOrder.back();
        table.remove(lru.first);
        usageOrder.pop_back();
    }

    usageOrder.emplace_front(key, value);
    table.insert(key, usageOrder.begin());
}
    
template<typename Key, typename Value>
bool HTCache<Key, Value>::Contains(const Key& key) const {
    return table.contains(key);
}

template<typename Key, typename Value>
void HTCache<Key, Value>::PrintCache() const {
    for (const auto& [key, value] : usageOrder) {
        std::cout << key << ": " << value << std::endl;
    }
}

template<typename K, typename V>
std::ostream& operator<<(std::ostream& os, const HTCache<K, V>& cache) {
    for (const auto& [key, value] : cache.usageOrder) {
        os << key << ": " << value << std::endl;
    }
    return os;
}


