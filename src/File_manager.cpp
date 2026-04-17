#include "File_manager.hpp"
#include <fstream>
#include <sstream>
#include <iostream>
#include <stdexcept>
#include <ranges>
#include <algorithm>


std::vector<Recipe> FileManager::load_recipes(const std::string& file_path) {
    std::vector<Recipe> recipes;
    std::ifstream file(file_path);
    if (!file.is_open()) {
        throw std::runtime_error("Could not open file: " + file_path);
    }

    std::string line;
    while (std::getline(file, line)) {
        if (line.empty()) continue;

        std::stringstream ss(line);
        std::string token;
        std::vector<std::string> tokens;
        
        while (std::getline(ss, token, ';')) {
            tokens.push_back(token);
        }

        if (tokens.size() < 5) {
            std::cerr << "Invalid recipe format (less than 5 fields)\n";
            continue;
        }

        try {
            std::string name = tokens[0];
            std::string cooking_time = tokens[1];
            Difficulty diff;
            if (tokens[2] == "Easy") diff = Difficulty::EASY;
            else if (tokens[2] == "Medium") diff = Difficulty::MEDIUM;
            else if (tokens[2] == "Hard") diff = Difficulty::HARD;
            else throw std::invalid_argument("Invalid difficulty");
            unsigned int portions = std::stoul(tokens[3]);
            std::string instructions = tokens[4];
            std::vector<Ingredient> ingredients;
            auto parsed_ingredients = tokens 
                | std::views::drop(5)
                | std::views::filter([](const std::string& t) { return !t.empty(); })
                | std::views::transform([](const std::string& t) {
                    size_t pos = t.find('-');
                    if (pos == std::string::npos) throw std::invalid_argument("Invalid ingredient format");
                    return Ingredient(t.substr(0, pos), std::stoi(t.substr(pos + 1)));
                });
            std::ranges::copy(parsed_ingredients, std::back_inserter(ingredients));
            Recipe recipe(name, cooking_time, diff, portions, ingredients, instructions);
            recipes.push_back(recipe);
        } catch (const std::exception& e) {
            std::cerr << "Skipping invalid recipe line due to: " << e.what() << "\n";
            continue;
        }
    }
    return recipes;
}
