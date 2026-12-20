#include "search/search.hpp"

#include <algorithm>
#include <cctype>
#include <unordered_set>

namespace search {
    std::vector<std::string> tokenize(const std::string& text) {
        std::vector<std::string> words;
        std::string word;
        for (unsigned char c : text) {
            if (c == '\'') {
                continue;
            }
            if (std::isalnum(c)) {
                word += static_cast<char>(std::tolower(c));
            } else if (!word.empty()) {
                words.push_back(word);
                word.clear();
            }
        }
        if (!word.empty()) {
            words.push_back(word);
        }
        return words;
    }

    std::vector<Result> findDocs(const std::vector<Document>& docs, const std::string& query,
                                 std::size_t top) {
        auto words = tokenize(query);
        std::unordered_set<std::string> tokens(words.begin(), words.end());

        std::vector<Result> results;
        for (std::size_t i = 0; i < docs.size(); ++i) {
            std::size_t total = 0;
            for (const auto& word : tokenize(docs[i].content)) {
                if (tokens.count(word)) {
                    ++total;
                }
            }
            if (total > 0) {
                results.push_back({i, total});
            }
        }

        std::stable_sort(results.begin(), results.end(), [](const Result& a, const Result& b) {
            return a.total > b.total;
        });

        if (top > 0 && top < results.size()) {
            results.resize(top);
        }
        return results;
    }
}
