#include "search/reader.hpp"
#include "search/search.hpp"

#include <charconv>
#include <exception>
#include <iostream>
#include <string_view>
#include <utility>

int main(int argc, char* argv[]) {
    std::vector<std::filesystem::path> paths;
    std::string query;
    std::size_t top = 0;

    for (int i = 1; i < argc; ++i) {
        std::string_view arg = argv[i];
        if (arg == "--docs") {
            while (i + 1 < argc && std::string_view(argv[i + 1]).substr(0, 2) != "--") {
                paths.emplace_back(argv[++i]);
            }
        } else if (arg == "--query" && i + 1 < argc) {
            query = argv[++i];
        } else if (arg == "--top" && i + 1 < argc) {
            std::string_view value = argv[++i];
            auto end = value.data() + value.size();
            auto res = std::from_chars(value.data(), end, top);
            if (res.ec != std::errc() || res.ptr != end || top == 0) {
                std::cerr << "--top must be a positive integer\n";
                return 1;
            }
        } else {
            std::cerr << "Invalid argument: " << arg << '\n';
            return 1;
        }
    }

    if (paths.empty() || query.empty()) {
        std::cerr << "Usage: search --docs <file> [file ...] --query <text> [--top K]\n";
        return 1;
    }

    std::vector<search::Document> docs;
    for (const auto& path : paths) {
        try {
            auto items = search::getReader(path).read(path);
            for (auto& doc : items) {
                docs.push_back(std::move(doc));
            }
        } catch (const std::exception& e) {
            std::cerr << path.string() << ": " << e.what() << '\n';
            return 1;
        }
    }

    auto results = search::findDocs(docs, query, top);
    for (std::size_t i = 0; i < results.size(); ++i) {
        const auto& doc = docs[results[i].index];
        std::cout << i + 1 << ". " << doc.path.filename().string() << " - \"" << doc.title << "\"\n";
        std::cout << "total: " << results[i].total << "\n\n";
    }
}
