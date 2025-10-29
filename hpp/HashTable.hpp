#pragma once
#include <vector>
#include <list>
#include <iostream>
#include <optional>
#include "IDictionary.hpp"
#include <functional>

template <class K, class V>
class HashTable: public IDictionary<K, V> {
    private:
        size_t hashFunction(const K& key) const {
            return std::hash<K>()(key) % capacity;
        }
        size_t capacity;
        size_t count; // количество элементов в таблице

        std::vector<std::list<std::pair<K, V>>> table;


    public:
        HashTable(size_t initial_capacity = 16);
        HashTable(const HashTable<K, V>& other);
        ~HashTable();

        void insert(const K& key, const V& value);
        void remove(const K& key);
        bool contains(const K& key) const;

        std::optional<V> get(const K& key) const;

        size_t getCapacity() const;
        size_t getSize() const; // количество элементов в таблице

        void restructure(size_t new_capacity);

        V& operator[](const K& key) {
            size_t index = hashFunction(key);
            auto& bucket = table[index];
            for (auto& [k, v] : bucket)
                if (k == key)
                    return v;
            
            bucket.emplace_back(key, V{});
            ++count;
            return bucket.back().second;
        }

        const V& operator[](const K& key) const {
            size_t index = hashFunction(key);
            const auto& bucket = table[index];
            for (const auto& [k, v] : bucket)
                if (k == key)
                    return v;
            throw std::runtime_error("Key not found");
        }

};



template <class K, class V>
HashTable<K, V>::HashTable(size_t initial_capacity)
    : capacity(initial_capacity), count(0), table(initial_capacity) {}

template <class K, class V>
HashTable<K, V>::HashTable(const HashTable<K, V>& other)
    : capacity(other.capacity), count(other.count), table(other.table) {}


template <class K, class V>
HashTable<K, V>::~HashTable() {}


template <class K, class V>
bool HashTable<K, V>::contains(const K& key) const {
    size_t index = hashFunction(key);
    const auto& bucket = table[index];
    for (const auto& [k, _] : bucket)
        if (k == key)
            return true;
    return false;
}

template <class K, class V>
void HashTable<K, V>::insert(const K& key, const V& value) {
    size_t index = hashFunction(key);
    auto& bucket = table[index];
    for (auto& [k, v] : bucket) {
        if (k == key) {
            v = value; // обновляем существующий ключ
            return;
        }
    }
    bucket.emplace_back(key, value); // добавляем новую пару
    ++count;
}

template <class K, class V>
void HashTable<K, V>::remove(const K& key) {
    size_t index = hashFunction(key);
    auto& bucket = table[index];
    for (auto it = bucket.begin(); it != bucket.end(); ++it) {
        if (it->first == key) {
            bucket.erase(it);
            --count;
            return;
        }
    }
    // throw std::runtime_error("Key not found");
}

template <class K, class V>
std::optional<V> HashTable<K, V>::get(const K& key) const {
    size_t index = hashFunction(key);
    const auto& bucket = table[index];
    for (const auto& [k, v] : bucket)
        if (k == key)
            return v;
    return std::nullopt; 
}

template <class K, class V>
size_t HashTable<K, V>::getCapacity() const {return capacity;}

template <class K, class V>
size_t HashTable<K, V>::getSize() const {return count;}


template <class K, class V>
void HashTable<K, V>::restructure(size_t new_capacity) {
    std::vector<std::list<std::pair<K, V>>> new_table(new_capacity);

    for (const auto& bucket : table) {
        for (const auto& [key, value] : bucket) {
            size_t new_index = std::hash<K>()(key) % new_capacity;
            new_table[new_index].emplace_back(key, value);
        }
    }

    table = std::move(new_table);
    capacity = new_capacity;
}

