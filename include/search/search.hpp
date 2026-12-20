#pragma once

#include "search/document.hpp"

#include <cstddef>
#include <vector>

namespace search {
    struct Result {
        std::size_t index;
        std::size_t total;
        std::size_t size;
        std::vector<std::size_t> counts;
    };

    std::vector<std::string> tokenize(const std::string& text);
    std::vector<Result> findDocs(const std::vector<Document>& docs,
                                 const std::vector<std::string>& words, std::size_t top = 0);
}
