#include "Recipe.hpp"
#include "File_manager.hpp"
#include <iostream>
#include <algorithm>

int main(int argc, char* argv[]) {
    std::string file_path = "../data/input_data.txt";
    if (argc > 1) {
        file_path = argv[1];
    }

    std::cout << "Trying to load recipes from txt file: " << file_path << "\n";
    std::vector<Recipe> recipes = FileManager::load_recipes(file_path);
    
    if (recipes.empty()) {
        std::cerr << "No recipes loaded.\n";
        return 1;
    }

    std::cout << "Loaded " << recipes.size() << " valid recipes.\n";

    Recipe recipe = recipes[0]; 
    std::cout << "\nFirst recipe:\n";
    std::cout << recipe << "\n";

    std::cout << "Operations on Ingredients:\n";
    std::cout << "Has flour? " << (recipe.is_ingredient_by_name("flour") ? "Yes" : "No") << "\n";
    std::cout << "Has exact Ingredient(\"milk\", 300)? " 
              << (recipe.is_ingredient(Ingredient("milk", 300)) ? "Yes" : "No") << "\n";

    std::cout << "\nAdding new ingredients (vanilla & chocolate chips)\n";
    recipe.add_ingredient(Ingredient("vanilla", 1));
    recipe.add_ingredient_by_name("chocolate chips", 50);
    std::cout << recipe << "\n";

    std::cout << "Replacing ingredient name (vanilla -> vanilla extract) and quantity (chocolate chips: 50 -> 100)\n";
    recipe.replace_ingredient_name(Ingredient("vanilla", 1), "vanilla extract");
    recipe.replace_ingredient_quantity(Ingredient("chocolate chips", 50), 100);
    std::cout << recipe << "\n";

    std::cout << "Removing salt and eggs\n";
    recipe.remove_ingredient_by_name("salt");
    recipe.remove_ingredient(Ingredient("eggs", 2));
    std::cout << recipe << "\n";

    unsigned int count_less_than_150 = recipe.get_ingredients_quantity_NotMore_input_count(150);
    std::cout << "Ingredients with quantity <= 150: " << count_less_than_150 << "\n";
    std::cout << "\nSorting by Name:\n";
    recipe.sort_ingredients_by_name();
    std::cout << recipe << "\n";
    std::cout << "Sorting by Quantity:\n";
    recipe.sort_ingredients_by_quantity();
    std::cout << recipe << "\n";

    std::ranges::for_each(recipes, [](Recipe& recipe){
        std::cout << recipe << "\n";
    });

    return 0;
}