#pragma once

#include <string>
#include <vector>
#include <sstream>
#include <iostream>
#include <cctype>
#include "HashTable.hpp"
#include "Set.hpp"

enum class PageSizeType {
    BY_WORDS,
    BY_CHARS
};

template <typename K = std::string, typename V = int>
class AlphabetIndex {
private:
    HashTable<K, Set<V>> index;   
    PageSizeType type;            // тип ограничения
    size_t pageSize;           
    std::vector<std::string> words;

    static std::vector<std::string> splitWords(const std::string& text) {
        std::istringstream iss(text);
        std::vector<std::string> result;
        std::string word;
        while (iss >> word) {
            // удаляем пунктуацию по краям
            while (!word.empty() && std::ispunct(word.front())) word.erase(word.begin());
            while (!word.empty() && std::ispunct(word.back())) word.pop_back();
            if (!word.empty())
                result.push_back(word);
        }
        return result;
    }

    // проверка ограничения по странице
    bool canAddWord(const std::vector<std::string>& currentPage, const std::string& nextWord) const {
        if (type == PageSizeType::BY_WORDS)
            return currentPage.size() < pageSize;

        // BY_CHARS
        size_t totalChars = 0;
        for (const auto& w : currentPage)
            totalChars += w.size();
        totalChars += nextWord.size();
        totalChars += currentPage.empty() ? 0 : currentPage.size(); // пробелы

        return totalChars <= pageSize;
    }

    // первая страница ≤ 1/2, каждая 10-я ≤ 3/4
    size_t effectivePageLimit(size_t pageNum) const {
        if (pageNum == 0)
            return std::max<size_t>(1, pageSize / 2);
        if ((pageNum + 1) % 10 == 0)
            return std::max<size_t>(1, (pageSize * 3) / 4);
        return pageSize;
    }

    // разбиение слов по страницам
    std::vector<std::vector<std::string>> paginate() const {
        std::vector<std::vector<std::string>> pages;
        std::vector<std::string> currentPage;
        size_t pageNum = 0;
        size_t currentLimit = effectivePageLimit(pageNum);

        for (const auto& word : words) {
            if (type == PageSizeType::BY_WORDS) {
                if (currentPage.size() >= currentLimit) {
                    pages.push_back(currentPage);
                    currentPage.clear();
                    pageNum++;
                    currentLimit = effectivePageLimit(pageNum);
                }
                currentPage.push_back(word);
            } else { // BY_CHARS
                size_t totalLen = 0;
                for (const auto& w : currentPage) totalLen += w.size();
                totalLen += currentPage.empty() ? 0 : currentPage.size() - 1; // пробелы

                if (totalLen + word.size() + (currentPage.empty() ? 0 : 1) > currentLimit) {
                    pages.push_back(currentPage);
                    currentPage.clear();
                    pageNum++;
                    currentLimit = effectivePageLimit(pageNum);
                }
                currentPage.push_back(word);
            }
        }

        if (!currentPage.empty())
            pages.push_back(currentPage);
        return pages;
    }

public:
    AlphabetIndex(const std::string& text, size_t pageSize, PageSizeType type)
        : type(type), pageSize(pageSize) {
        words = splitWords(text);
    }

    // индекс
    void build() {
        auto pages = paginate();
        for (size_t i = 0; i < pages.size(); ++i) {
            for (const auto& word : pages[i]) {
                if (!index.contains(word))
                    index.insert(word, Set<int>());
                index.get(word).value().insert(static_cast<int>(i + 1)); // страницы нумеруются с 1
            }
        }
    }

    void print() const {
        auto keys = index.keys();
        std::sort(keys.begin(), keys.end());
        for (const auto& key : keys) {
            std::cout << key << " → ";
            auto pageSet = index.get(key);
            if (pageSet.has_value())
                pageSet.value().print();
            std::cout << std::endl;
        }
    }

    
    friend std::ostream& operator<<(std::ostream& os, const AlphabetIndex<K, V>& ai) {
        auto keys = ai.index.keys();
        std::sort(keys.begin(), keys.end());
        for (const auto& key : keys) {
            os << key << " → ";
            auto pageSet = ai.index.get(key);
            if (pageSet.has_value())
                pageSet.value().print(os);
            os << std::endl;
        }
        return os;
    }

    const HashTable<K, Set<V>>& getIndex() const {
        return index;
    }

};
