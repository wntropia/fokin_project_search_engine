    #include "search/reader.hpp"

#include <algorithm>
#include <fstream>
#include <stdexcept>

namespace search {
    static std::vector<std::string> parseRow(const std::string& line) {
        std::vector<std::string> row;
        std::size_t i = 0;

        while (true) {
            std::string value;
            if (i < line.size() && line[i] == '"') {
                ++i;
                while (true) {
                    if (i == line.size()) {
                        throw std::runtime_error("Unclosed quote");
                    }
                    char c = line[i++];
                    if (c == '"') {
                        if (i == line.size() || line[i] != '"') {
                            break;
                        }
                        ++i;
                    }
                    value += c;
                }
            } else {
                while (i < line.size() && line[i] != ',') {
                    if (line[i] == '"') {
                        throw std::runtime_error("Unexpected quote");
                    }
                    value += line[i++];
                }
            }

            row.push_back(value);
            if (i == line.size()) {
                return row;
            }
            if (line[i++] != ',') {
                throw std::runtime_error("Expected a comma");
            }
        }
    }

    static std::size_t findColumn(const std::vector<std::string>& header, const std::string& name) {
        auto it = std::find(header.begin(), header.end(), name);
        if (it == header.end()) {
            throw std::runtime_error("Missing column: " + name);
        }
        return it - header.begin();
    }

    std::vector<Document> CsvReader::read(const std::filesystem::path& path) const {
        std::ifstream file(path);
        if (!file) {
            throw std::runtime_error("Cannot open file");
        }

        std::string line;
        if (!std::getline(file, line)) {
            throw std::runtime_error("Cannot read CSV header");
        }
        if (!line.empty() && line.back() == '\r') {
            line.pop_back();
        }

        auto header = parseRow(line);
        auto title = findColumn(header, "title");
        auto content = findColumn(header, "content");

        std::vector<Document> docs;
        while (std::getline(file, line)) {
            if (!line.empty() && line.back() == '\r') {
                line.pop_back();
            }
            if (line.empty()){continue;}
            auto row = parseRow(line);
            if (row.size() != header.size()) {
                throw std::runtime_error("Wrong number of columns");
            }
            docs.push_back({path, row[title], row[content]});
        }
        if (file.bad()) {
            throw std::runtime_error("Cannot read file");
        }
        return docs;
    }
}
