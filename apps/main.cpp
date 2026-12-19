#include "search/reader.hpp"

#include <exception>
#include <iostream>
#include <string_view>

int main(int argc, char* argv[]) {
    if (argc < 3 || std::string_view(argv[1]) != "--docs") {
        std::cerr << "Usage: search --docs <file.csv> [file.csv ...]\n";
        return 1;
    }

    for (int i = 2; i < argc; ++i) {
        try {
            std::filesystem::path path = argv[i];
            auto docs = search::getReader(path).read(path);
            for (const auto& doc : docs) {
                std::cout << doc.path.filename().string() << " - " << doc.title << '\n';
                std::cout << doc.content << "\n\n";
            }
        } catch (const std::exception& e) {
            std::cerr << argv[i] << ": " << e.what() << '\n';
            return 1;
        }
    }
}
