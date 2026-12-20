#include "search/spellcheck.hpp"
#include "search/search.hpp"

#include <algorithm>
#include <numeric>

namespace search {
    static std::size_t distance(const std::string& a, const std::string& b) {
        std::vector<std::size_t> prev(b.size() + 1), cur(b.size() + 1);
        std::iota(prev.begin(), prev.end(), std::size_t{0});

        for (std::size_t i = 1; i <= a.size(); ++i) {
            cur[0] = i;
            for (std::size_t j = 1; j <= b.size(); ++j) {
                auto cost = prev[j - 1] + (a[i - 1] != b[j - 1]);
                cur[j] = std::min({prev[j] + 1, cur[j - 1] + 1, cost});
            }
            prev.swap(cur);
        }
        return prev.back();
    }

    SpellChecker::SpellChecker(const std::vector<Document>& docs) {
        for (const auto& doc : docs) {
            for (const auto& word : tokenize(doc.content)) {
                ++freq_[word];
            }
        }
    }

    std::string SpellChecker::correct(const std::string& word) const {
        if (freq_.count(word)) {
            return word;
        }

        std::string best;
        std::size_t bestDist = 3;
        std::size_t bestCount = 0;
        for (const auto& [token, count] : freq_) {
            if (word.size() > token.size() + 2 || token.size() > word.size() + 2) {
                continue;
            }

            auto dist = distance(word, token);
            if (dist > 2) {
                continue;
            }
            if (dist < bestDist || (dist == bestDist && count > bestCount)) {
                best = token;
                bestDist = dist;
                bestCount = count;
            }
        }
        return best;
    }
}
