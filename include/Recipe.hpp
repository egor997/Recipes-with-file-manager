#pragma once
#include <string>
#include <vector>
#include "Ingredient.hpp"


enum class Difficulty {
    EASY,
    MEDIUM,
    HARD
};

class Recipe {
    private:
        std::string name;
        std::string cooking_time;
        Difficulty difficulty;
        unsigned int ready_portions;
        std::vector<Ingredient> ingredients;
        std::string cooking_instructions;

        // validators
        static void is_duplicate(const Ingredient& ingr);

    public:
        // getters

        // setters
        
        // operations on ingredients
        bool is_ingredient(const Ingredient& to_find) const;
        bool is_ingredient_by_name(const std::string& to_find) const;
        bool add_ingredient(const Ingredient& to_add);
        bool add_ingredient_by_name(const std::string& name, int quantity);
        bool remove_ingredient(const Ingredient& to_find);
        bool remove_ingredient_by_name(const std::string& name);
        // TODO: check if this modification of ingredients is enough
        bool replace_ingredient_name(const Ingredient& ingredient, const std::string& name);
        bool replace_ingredient_quantity(const Ingredient& ingredient, int quantity);
        unsigned int get_ingredients_quantity_NotMore_input_count() const;
        void sort_ingredients_by_name();
        void sort_ingredients_by_quantity();
};