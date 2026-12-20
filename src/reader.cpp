#include "search/reader.hpp"

#include <cctype>
#include <map>
#include <stdexcept>

namespace search {
    const DocumentReader& getReader(const std::filesystem::path& path) {
        static const CsvReader csv;
        static const JsonReader json;
        static const XlsxReader xlsx;

        static const std::map<std::string, const DocumentReader*> readers = {
            {".csv", &csv},
            {".json", &json},
            {".xlsx", &xlsx}
        };

        std::string ext = path.extension().string();
        for (char& c : ext) {
            c = static_cast<char>(std::tolower(static_cast<unsigned char>(c)));
        }

        auto it = readers.find(ext);
        if (it == readers.end()) {
            throw std::runtime_error("Unsupported file format");
        }
        return *it->second;
    }
}