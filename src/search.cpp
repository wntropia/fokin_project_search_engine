#include "search/search.hpp"

#include <algorithm>
#include <cctype>
#include <unordered_map>
#include <utility>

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

    std::vector<Result> findDocs(const std::vector<Document>& docs,
                                 const std::vector<std::string>& words, std::size_t top) {
        if (words.empty()) {
            return {};
        }

        std::unordered_map<std::string, std::size_t> positions;
        for (std::size_t i = 0; i < words.size(); ++i) {
            positions[words[i]] = i;
        }

        std::vector<Result> results;
        for (std::size_t i = 0; i < docs.size(); ++i) {
            auto tokens = tokenize(docs[i].content);
            Result res{i, 0, tokens.size(), std::vector<std::size_t>(words.size())};
            for (const auto& token : tokens) {
                auto it = positions.find(token);
                if (it != positions.end()) {
                    ++res.counts[it->second];
                    ++res.total;
                }
            }
            if (res.total > 0) {
                results.push_back(std::move(res));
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
