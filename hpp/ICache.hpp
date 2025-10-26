# pragma once

template<typename Key, typename Value>
class ICache {
public:
    virtual Value Get(const Key& key) = 0;
    virtual void Put(const Key& key, const Value& value) = 0;
    virtual bool Contains(const Key& key) const = 0;
    virtual void PrintCache() const = 0;
    virtual ~ICache() = default;
};
