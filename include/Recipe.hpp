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
        static void validate_not_empty(const std::string& val, const std::string& field_name);
        static void validate_cooking_time(const std::string& val);
        static void validate_ready_portions(unsigned int val);

    public:
        Recipe(const std::string& name, const std::string& cooking_time,
            Difficulty difficulty, unsigned int ready_portions,
            const std::vector<Ingredient>& ingredients,
            const std::string& cooking_instructions);

        // getters
        std::string get_name() const;
        std::string get_cooking_time() const;
        Difficulty get_difficulty() const;
        unsigned int get_ready_portions() const;
        std::vector<Ingredient> get_ingredients() const;
        std::string get_cooking_instructions() const;
        unsigned int get_ingredients_quantity_NotMore_input_count(int input_count) const;

        // setters
        void set_name(const std::string& new_val);
        void set_cooking_time(const std::string& new_val);
        void set_difficulty(Difficulty new_val);
        void set_ready_portions(unsigned int new_val);
        void set_ingredients(const std::vector<Ingredient>& new_val);
        void set_cooking_instructions(const std::string& new_val);
        
        // operations on ingredients
        void is_duplicate(const Ingredient& ingredients) const;
        void contains_duplicates(const std::vector<Ingredient>& ingredients) const;
        bool is_ingredient(const Ingredient& to_find) const;
        bool is_ingredient_by_name(const std::string& to_find) const;
        void add_ingredient(const Ingredient& to_add);
        void add_ingredient_by_name(const std::string& name, int quantity);
        bool remove_ingredient(const Ingredient& to_find);
        bool remove_ingredient_by_name(const std::string& name);
        // TODO: check if this modification of ingredients is enough
        bool replace_ingredient_name(const Ingredient& ingredient, const std::string& name);
        bool replace_ingredient_quantity(const Ingredient& ingredient, int quantity);
        void sort_ingredients_by_name();
        void sort_ingredients_by_quantity();
};