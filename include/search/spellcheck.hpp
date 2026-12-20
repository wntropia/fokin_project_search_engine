#pragma once

#include "search/document.hpp"

#include <cstddef>
#include <map>
#include <vector>

namespace search {
    class SpellChecker {
    public:
        explicit SpellChecker(const std::vector<Document>& docs);
        std::string correct(const std::string& word) const;

    private:
        std::map<std::string, std::size_t> freq_;
    };
}
