#pragma once

#include "search/document.hpp"

#include <vector>

namespace search {
    class DocumentReader {
    public:
        virtual ~DocumentReader() = default;
        virtual std::vector<Document> read(const std::filesystem::path& path) const = 0;
    };

    class CsvReader : public DocumentReader {
    public:
        std::vector<Document> read(const std::filesystem::path& path) const override;
    };

    class JsonReader : public DocumentReader {
    public:
        std::vector<Document> read(const std::filesystem::path& path) const override;
    };

    class XlsxReader : public DocumentReader {
    public:
        std::vector<Document> read(const std::filesystem::path& path) const override;
    };

    const DocumentReader& getReader(const std::filesystem::path& path);
}
