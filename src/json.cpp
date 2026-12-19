#include "search/reader.hpp"

#include <fstream>
#include <stdexcept>
#include <nlohmann/json.hpp>

namespace search {
    std::vector<Document> JsonReader::read(const std::filesystem::path& path) const {
        std::ifstream file(path);
        if (!file) {
            throw std::runtime_error("Cannot open file");
        }

        auto data = nlohmann::json::parse(file);
        if (!data.is_array()) {
            throw std::runtime_error("Expected an array of documents");
        }

        std::vector<Document> docs;
        for (const auto& item : data) {
            if (!item.contains("title") || !item.contains("content")) {
                throw std::runtime_error("Missing title or content");
            }
            if (!item["title"].is_string() || !item["content"].is_string()) {
                throw std::runtime_error("Title and content must be strings");
            }

            docs.push_back({path, item["title"].get<std::string>(), item["content"].get<std::string>()});
        }
        return docs;
    }
}
