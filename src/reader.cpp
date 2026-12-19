#include "search/reader.hpp"

#include <stdexcept>

namespace search {
    const DocumentReader& getReader(const std::filesystem::path& path) {
        static const CsvReader csv;

        if (path.extension() == ".csv") {
            return csv;
        }
        throw std::runtime_error("Unsupported file format");
    }
}
