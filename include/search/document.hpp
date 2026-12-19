#pragma once

#include <filesystem>
#include <string>

namespace search {
    struct Document {
        std::filesystem::path path;
        std::string title;
        std::string content;
    };
}
