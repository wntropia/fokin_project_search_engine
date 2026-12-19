#include "search/reader.hpp"

#include <cstdint>
#include <stdexcept>
#include <OpenXLSX.hpp>

namespace search {
    static std::string readCell(OpenXLSX::XLWorksheet& sheet, std::uint32_t row, std::uint16_t col) {
        auto cell = sheet.cell(row, col);
        if (cell.value().type() == OpenXLSX::XLValueType::Empty) {
            return "";
        }
        return cell.value().get<std::string>();
    }

    std::vector<Document> XlsxReader::read(const std::filesystem::path& path) const {
        OpenXLSX::XLDocument file;
        file.open(path.string());
        auto sheet = file.workbook().worksheet(1);

        std::uint16_t title = 0;
        std::uint16_t content = 0;
        auto columns = sheet.columnCount();
        for (std::uint16_t i = 1; i <= columns; ++i) {
            auto name = readCell(sheet, 1, i);
            if (name == "title") {
                title = i;
            } else if (name == "content") {
                content = i;
            }
        }
        if (title == 0 || content == 0) {
            throw std::runtime_error("Missing title or content column");
        }

        std::vector<Document> docs;
        auto rows = sheet.rowCount();
        for (std::uint32_t i = 2; i <= rows; ++i) {
            docs.push_back({path, readCell(sheet, i, title), readCell(sheet, i, content)});
        }
        return docs;
    }
}
