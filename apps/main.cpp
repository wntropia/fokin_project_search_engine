#include "search/reader.hpp"
#include "search/search.hpp"
#include "search/spellcheck.hpp"

#include <algorithm>
#include <charconv>
#include <exception>
#include <iomanip>
#include <iostream>
#include <string_view>
#include <unordered_set>
#include <utility>

std::vector<std::string> prepareQuery(const std::string& query, const search::SpellChecker& checker) {
    std::vector<std::string> words;
    std::unordered_set<std::string> seen;
    for (const auto& word : search::tokenize(query)) {
        if (!seen.insert(word).second) {
            continue;
        }

        auto token = checker.correct(word);
        if (token.empty()) {
            std::cout << "excluded: " << word << '\n';
            continue;
        }
        if (word != token) {
            std::cout << "corrected: " << word << " -> " << token << '\n';
        }
        if (std::find(words.begin(), words.end(), token) == words.end()) {
            words.push_back(token);
        }
    }
    return words;
}

void printResults(const std::vector<search::Document>& docs, const std::vector<std::string>& words,
                  const std::vector<search::Result>& results) {
    std::cout << std::fixed << std::setprecision(2);
    for (std::size_t i = 0; i < results.size(); ++i) {
        const auto& res = results[i];
        const auto& doc = docs[res.index];
        std::cout << i + 1 << ". " << doc.path.filename().string() << " - \"" << doc.title << "\"\n";
        for (std::size_t j = 0; j < words.size(); ++j) {
            if (j > 0) {
                std::cout << ", ";
            }
            std::cout << words[j] << ": " << res.counts[j];
        }
        double percent = 100.0 * res.total / res.size;
        std::cout << "\ntotal: " << res.total << " of " << res.size << " tokens (" << percent << "%)\n\n";
    }
}

int main(int argc, char* argv[]) {
    std::vector<std::filesystem::path> paths;
    std::string query;
    std::size_t top = 0;

    for (int i = 1; i < argc; ++i) {
        std::string_view arg = argv[i];
        if (arg == "--docs") {
            auto start = paths.size();
            while (i + 1 < argc && std::string_view(argv[i + 1]).substr(0, 2) != "--") {
                paths.emplace_back(argv[++i]);
            }
            if (paths.size() == start) {
                std::cerr << "Expected files after --docs\n";
                return 1;
            }
        } else if (arg == "--query") {
            if (i + 1 == argc || std::string_view(argv[i + 1]).substr(0, 2) == "--" || !query.empty()) {
                std::cerr << "Expected one query after --query\n";
                return 1;
            }
            query = argv[++i];
        } else if (arg == "--top" && i + 1 < argc && top == 0) {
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

    search::SpellChecker checker(docs);
    auto words = prepareQuery(query, checker);
    auto results = search::findDocs(docs, words, top);
    printResults(docs, words, results);
}
