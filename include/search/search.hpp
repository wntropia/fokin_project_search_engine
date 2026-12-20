#pragma once

#include "search/document.hpp"

#include <cstddef>
#include <vector>

namespace search {
    struct Result {
        std::size_t index;
        std::size_t total;
    };

    std::vector<std::string> tokenize(const std::string& text);
    std::vector<Result> findDocs(const std::vector<Document>& docs, const std::string& query,
                                 std::size_t top = 0);
}
