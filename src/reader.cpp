#include "search/reader.hpp"

#include <stdexcept>

namespace search {
    const DocumentReader& getReader(const std::filesystem::path& path) {
        static const CsvReader csv;
        static const JsonReader json;
        static const XlsxReader xlsx;

        if (path.extension() == ".csv") {
            return csv;
        }
        if (path.extension() == ".json") {
            return json;
        }
        if (path.extension() == ".xlsx") {
            return xlsx;
        }
        throw std::runtime_error("Unsupported file format");
    }
}
