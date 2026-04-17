#include "Recipe.hpp"
#include <regex>
#include <stdexcept>
#include <ranges>
#include <algorithm>
Recipe::Recipe(const std::string& name, const std::string& cooking_time,
            Difficulty difficulty, unsigned int ready_portions,
            const std::vector<Ingredient>& ingredients,
            const std::string& cooking_instructions) {
    set_name(name);
    set_cooking_time(cooking_time);
    set_difficulty(difficulty);
    set_ready_portions(ready_portions);
    set_ingredients(ingredients);
    set_cooking_instructions(cooking_instructions);
}

void Recipe::validate_not_empty(const std::string& val, const std::string& field_name) {
    bool has_non_whitespace = false;
    for (char c : val) {
        if (!std::isspace(static_cast<unsigned char>(c))) {
            has_non_whitespace = true;
            break;
        }
    }
    if (val.empty() || !has_non_whitespace) {
        throw std::invalid_argument(field_name + " can't be empty");
    }
}

void Recipe::validate_cooking_time(const std::string& val) {
    if (val.empty()) {
        throw std::invalid_argument("Cooking time cannot be empty");
    }
    
    // Regex matches formats like "1h", "30m", "1h 30m"
    std::regex time_pattern(R"(^(\d+\s*h)?\s*(\d+\s*m)?$)");
    if (!std::regex_match(val, time_pattern)) {
        throw std::invalid_argument("Invalid cooking time format. Use something like '1h 30m', '45m', '2h'.");
    }

    // Ensure it's not effectively zero (e.g. "0h 0m")
    std::regex zero_pattern(R"(^[0\s]*[hm]*[0\s]*[hm]*$)");
    if (std::regex_match(val, zero_pattern)) {
        throw std::invalid_argument("Cooking time must be greater than zero");
    }
}

void Recipe::validate_ready_portions(unsigned int val) {
    if (val == 0) {
        throw std::invalid_argument("Ready portions must be greater than 0");
    }
}

// Getters
std::string Recipe::get_name() const { return name; }
std::string Recipe::get_cooking_time() const { return cooking_time; }
std::string Recipe::get_difficulty() const {
    switch(difficulty){
        case Difficulty::EASY: return "Easy";
        case Difficulty::MEDIUM: return "Medium";
        case Difficulty::HARD: return "Hard";
        default: return "Unknown";
    }
}
unsigned int Recipe::get_ready_portions() const { return ready_portions; }
std::vector<Ingredient> Recipe::get_ingredients() const { return ingredients; }
std::string Recipe::get_cooking_instructions() const { return cooking_instructions; }

// Setters
void Recipe::set_name(const std::string& new_val) {
    validate_not_empty(new_val, "Recipe name");
    name = new_val;
}

void Recipe::set_cooking_time(const std::string& new_val) {
    validate_cooking_time(new_val);
    cooking_time = new_val;
}

void Recipe::set_difficulty(Difficulty new_val) {
    difficulty = new_val;
}

void Recipe::set_ready_portions(unsigned int new_val) {
    validate_ready_portions(new_val);
    ready_portions = new_val;
}

void Recipe::set_ingredients(const std::vector<Ingredient>& new_val) {
    contains_duplicates(new_val);
    if(new_val.empty()){
        throw std::invalid_argument("Ingredients cannot be empty");
    }
    ingredients = new_val;
}

void Recipe::set_cooking_instructions(const std::string& new_val) {
    validate_not_empty(new_val, "Cooking instructions");
    cooking_instructions = new_val;
}

// operations on ingredients
void Recipe::is_duplicate(const Ingredient& ingr) const {
    if (std::ranges::find(ingredients, ingr.get_name(), &Ingredient::get_name) != ingredients.end()) {
        throw std::invalid_argument("Ingredient already exists");
    }
}

void Recipe::contains_duplicates(const std::vector<Ingredient>& ingredients) const {
    auto sorted_ingredients = ingredients;
    std::ranges::sort(sorted_ingredients, {}, &Ingredient::get_name);
    if (std::ranges::adjacent_find(sorted_ingredients, {}, &Ingredient::get_name) != sorted_ingredients.end()) {
        throw std::invalid_argument("Ingredients contain duplicates");
    }
}

void Recipe::add_ingredient(const Ingredient& to_add) {
    is_duplicate(to_add);
    ingredients.push_back(to_add);
}

void Recipe::add_ingredient_by_name(const std::string& name, int quantity) {
    Ingredient ingredient(name, quantity);
    add_ingredient(ingredient);
}

bool Recipe::remove_ingredient_by_name(const std::string& to_remove) {
    auto rem = std::ranges::find(ingredients, to_remove, &Ingredient::get_name);
    if (rem != ingredients.end()) {
        ingredients.erase(rem);
        return true;
    }
    return false;
}

bool Recipe::remove_ingredient(const Ingredient& to_remove) {
    return remove_ingredient_by_name(to_remove.get_name());
}

bool Recipe::is_ingredient_by_name(const std::string& to_find) const {
    return std::ranges::find(ingredients, to_find, &Ingredient::get_name) != ingredients.end();
}

bool Recipe::is_ingredient(const Ingredient& to_find) const {
    return is_ingredient_by_name(to_find.get_name());
}

bool Recipe::replace_ingredient_name(const Ingredient& ingredient, const std::string& name) {
    auto it = std::ranges::find(ingredients, ingredient.get_name(), &Ingredient::get_name);
    if (it != ingredients.end()) {
        if (ingredient.get_name() != name && is_ingredient_by_name(name)) {
            throw std::invalid_argument("Ingredient with the new name already exists");
        }
        it->set_name(name);
        return true;
    }
    return false;
}

bool Recipe::replace_ingredient_quantity(const Ingredient& ingredient, int quantity) {
    auto it = std::ranges::find(ingredients, ingredient.get_name(), &Ingredient::get_name);
    if (it != ingredients.end()) {
        it->set_quantity(quantity);
        return true;
    }
    return false;
}

unsigned int Recipe::get_ingredients_quantity_NotMore_input_count(int input_count) const {
    auto filtered_ingredients = std::views::filter(ingredients, [input_count](const Ingredient& ingr) {
    return ingr.get_quantity() <= input_count;
    });
    return std::ranges::distance(filtered_ingredients);
}

void Recipe::sort_ingredients_by_name() {
    std::ranges::sort(ingredients, {}, &Ingredient::get_name);
}

void Recipe::sort_ingredients_by_quantity() {
    std::ranges::sort(ingredients, {}, &Ingredient::get_quantity);
}

// overloading operators
std::ostream& operator<<(std::ostream& os, const Recipe& recipe) {
    os << "\nRecipe: " << recipe.get_name() << std::endl;
    os << "Cooking time: " << recipe.get_cooking_time() << std::endl;
    os << "Difficulty: " << recipe.get_difficulty() << std::endl;
    os << "Ready portions: " << recipe.get_ready_portions() << std::endl;
    os << "Ingredients: " << std::endl;
    std::ranges::for_each(recipe.get_ingredients(), [&os](const Ingredient& ingredient) {
        os << ingredient.get_name() << " - " << ingredient.get_quantity() << std::endl;
    });
    os << "Cooking instructions: " << recipe.get_cooking_instructions() << std::endl;
    return os;
}
