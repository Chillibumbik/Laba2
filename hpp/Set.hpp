#pragma once
#include "IDictionary.hpp"
#include "HashTable.hpp"

template <class T>
class Set {
private:
    IDictionary<T, bool>* dict;

public:
    Set();
    ~Set();

    void insert(const T& value);
    void remove(const T& value);

    bool contains(const T& value) const;

    size_t size() const;
};


template <class T>
Set<T>::Set() {
    dict = new HashTable<T, bool>();
}   

template <class T>
Set<T>::~Set() {
    delete dict;
}

template <class T>
void Set<T>::insert(const T& value) {
    dict->insert(value, true);
}   

template <class T>
void Set<T>::remove(const T& value) {
    dict->remove(value);
}

template <class T>
bool Set<T>::contains(const T& value) const {
    return dict->contains(value);
}

template <class T>
size_t Set<T>::size() const {
    return dict->getSize();
}

