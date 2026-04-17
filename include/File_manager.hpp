#pragma once
#include <vector>
#include <string>
#include "Recipe.hpp"

class FileManager {
public:
    static std::vector<Recipe> load_recipes(const std::string& file_path);
};
