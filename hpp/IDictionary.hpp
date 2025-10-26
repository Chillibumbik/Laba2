#pragma once
#include <optional>

template <class K, class V>
class IDictionary {
public:
    virtual ~IDictionary() = default;

    virtual void insert(const K& key, const V& value) = 0;
    virtual void remove(const K& key) = 0;
    virtual bool contains(const K& key) const = 0;
    virtual std::optional<V> get(const K& key) const = 0;

    virtual size_t getSize() const = 0;
    virtual size_t getCapacity() const = 0;
};
