#include "../include/AlphabetIndex.hpp"
#include "../include/Exceptions.hpp"
#include <cmath>

void AlphabetIndex::build(
    IDictionary<std::string, std::vector<int>>& dict,
    const std::string& text,
    int pageSize
) {
    if (pageSize <= 0) {
        throw InvalidArgumentException("Page size must be greater than 0");
    }

    std::istringstream stream(text);
    std::string word;
    std::vector<std::string> words;
    while (stream >> word) {
        words.push_back(word);
    }

    if (words.empty()) return;

    int currentPage = 1;
    int currentChars = 0;
    
    std::vector<std::vector<std::string>> pages; 
    std::vector<std::string> currentPageWords;

    for (size_t i = 0; i < words.size(); ++i) {
        const std::string& w = words[i];
        int neededChars = w.length() + (currentPageWords.empty() ? 0 : 1);

        int limit = pageSize;
        if (currentPage % 10 == 0) {
            limit = static_cast<int>(pageSize * 0.75);
        } else if (currentPage == 1) {
            limit = static_cast<int>(pageSize * 0.5);
        }

        if (currentChars + neededChars > limit && !currentPageWords.empty()) {
            pages.push_back(currentPageWords);
            currentPageWords.clear();
            currentPage++;
            currentChars = 0;
            
            limit = pageSize;
            if (currentPage % 10 == 0) {
                limit = static_cast<int>(pageSize * 0.75);
            }
            
            neededChars = w.length(); 
        }

        currentPageWords.push_back(w);
        currentChars += neededChars;

        std::vector<int> wordPages;
        dict.find(w, wordPages); 
        
        if (wordPages.empty() || wordPages.back() != currentPage) {
            wordPages.push_back(currentPage);
            dict.insert(w, wordPages); 
        }
    }

    if (!currentPageWords.empty()) {
        pages.push_back(currentPageWords);
    }
}

