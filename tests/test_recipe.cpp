#include <gtest/gtest.h>
#include "Recipe.hpp"

TEST(RecipeTest, TestConstructor) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200)}, "Mix and fry.");

    EXPECT_EQ(recipe.get_name(), "Pancakes");
    EXPECT_EQ(recipe.get_cooking_time(), "52h 30m");
    EXPECT_EQ(recipe.get_difficulty(), "Easy");
    EXPECT_EQ(recipe.get_ready_portions(), 4);
    EXPECT_EQ(recipe.get_ingredients().size(), 1);
    EXPECT_EQ(recipe.get_cooking_instructions(), "Mix and fry.");
}

TEST(RecipeTest, TestGettersAndSetters) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200)}, "Mix and fry.");
    std::vector<Ingredient> ingredients = {
        Ingredient("flour", 200),
        Ingredient("milk", 300)
    };
    recipe.set_ingredients(ingredients);
    recipe.set_name("Oatmeal");
    recipe.set_cooking_time("21m");
    recipe.set_difficulty(Difficulty::HARD);
    recipe.set_ready_portions(2);
    recipe.set_cooking_instructions("Mix and fry.");

    EXPECT_EQ(recipe.get_name(), "Oatmeal");
    EXPECT_EQ(recipe.get_cooking_time(), "21m");
    EXPECT_EQ(recipe.get_difficulty(), "Hard");
    EXPECT_EQ(recipe.get_ready_portions(), 2);
    EXPECT_EQ(recipe.get_ingredients().size(), 2);
    EXPECT_EQ(recipe.get_cooking_instructions(), "Mix and fry.");
}

TEST(RecipeTest, InvalidNameEmpty) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200)}, "Mix and fry.");
    EXPECT_THROW({
        recipe.set_name("");
    }, std::invalid_argument);
    
    EXPECT_THROW({
        recipe.set_name("   ");
    }, std::invalid_argument);
}

TEST(RecipeTest, ValidCookingTimeFormats) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200)}, "Mix and fry.");
    EXPECT_NO_THROW(recipe.set_cooking_time("1h"));
    EXPECT_NO_THROW(recipe.set_cooking_time("45m"));
    EXPECT_NO_THROW(recipe.set_cooking_time("120m"));
    EXPECT_NO_THROW(recipe.set_cooking_time("1h 30m"));
    EXPECT_NO_THROW(recipe.set_cooking_time("2 h  15 m"));
    EXPECT_NO_THROW(recipe.set_cooking_time("80h 59m"));
}

TEST(RecipeTest, InvalidCookingTimeFormats) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200)}, "Mix and fry.");
    EXPECT_THROW({
        recipe.set_cooking_time("1 hour");
    }, std::invalid_argument);
    
    EXPECT_THROW({
        recipe.set_cooking_time("30");
    }, std::invalid_argument);

    EXPECT_THROW({
        recipe.set_cooking_time("h");
    }, std::invalid_argument);
    
    EXPECT_THROW({
        recipe.set_cooking_time("m 30");
    }, std::invalid_argument);
}

TEST(RecipeTest, ZeroCookingTime) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200)}, "Mix and fry.");
    EXPECT_THROW({
        recipe.set_cooking_time("0m");
    }, std::invalid_argument);
    
    EXPECT_THROW({
        recipe.set_cooking_time("0h");
    }, std::invalid_argument);

    EXPECT_THROW({
        recipe.set_cooking_time("0h 0m");
    }, std::invalid_argument);
    
    EXPECT_THROW({
        recipe.set_cooking_time("");
    }, std::invalid_argument);
}

TEST(RecipeTest, InvalidReadyPortions) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200)}, "Mix and fry.");
    EXPECT_THROW({
        recipe.set_ready_portions(0);
    }, std::invalid_argument);
}

TEST(RecipeTest, InvalidCookingInstructions) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200)}, "Mix and fry.");
    EXPECT_THROW({
        recipe.set_cooking_instructions("");
    }, std::invalid_argument);
    
    EXPECT_THROW({
        recipe.set_cooking_instructions("   \t\n  ");
    }, std::invalid_argument);
}

TEST(RecipeTest, TestSetIngredients) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("oats", 200)}, "Mix and fry.");
    std::vector<Ingredient> ingr = {
        Ingredient("flour", 200),
        Ingredient("milk", 300)
    };
    EXPECT_NO_THROW(recipe.set_ingredients(ingr));
    ingr.push_back(Ingredient("flour", 200));
    EXPECT_THROW({
        recipe.set_ingredients(ingr);
    }, std::invalid_argument);
    ingr = {Ingredient("milk", 300)};
    EXPECT_NO_THROW(recipe.set_ingredients(ingr));
    EXPECT_EQ(recipe.get_ingredients().size(), 1);
    EXPECT_EQ(recipe.get_ingredients()[0].get_name(), "milk");
    EXPECT_EQ(recipe.get_ingredients()[0].get_quantity(), 300);
    ingr = {};
    EXPECT_THROW({
        recipe.set_ingredients(ingr);
    }, std::invalid_argument);
    EXPECT_EQ(recipe.get_ingredients().size(), 1);
}

TEST(RecipeTest, TestAddIngredient) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("oats", 200)}, "Mix and fry.");
    recipe.add_ingredient(Ingredient("flour", 200));
    EXPECT_EQ(recipe.get_ingredients().size(), 2);
    EXPECT_EQ(recipe.get_ingredients()[1].get_name(), "flour");
    EXPECT_EQ(recipe.get_ingredients()[1].get_quantity(), 200);
    recipe.add_ingredient(Ingredient("milk", 1));
    EXPECT_EQ(recipe.get_ingredients().size(), 3);
    EXPECT_EQ(recipe.get_ingredients()[2].get_name(), "milk");
    EXPECT_EQ(recipe.get_ingredients()[2].get_quantity(), 1);
    EXPECT_THROW({
        recipe.add_ingredient(Ingredient("flour", 200));
    }, std::invalid_argument);
}

TEST(RecipeTest, TestAddIngredientByName) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("oats", 200)}, "Mix and fry.");
    recipe.add_ingredient_by_name("flour", 200);
    EXPECT_EQ(recipe.get_ingredients().size(), 2);
    EXPECT_EQ(recipe.get_ingredients()[1].get_name(), "flour");
    EXPECT_EQ(recipe.get_ingredients()[1].get_quantity(), 200);
    recipe.add_ingredient_by_name("milk", 1);
    EXPECT_EQ(recipe.get_ingredients().size(), 3);
    EXPECT_EQ(recipe.get_ingredients()[2].get_name(), "milk");
    EXPECT_EQ(recipe.get_ingredients()[2].get_quantity(), 1);
    EXPECT_THROW({
        recipe.add_ingredient_by_name("flour", 200);
    }, std::invalid_argument);
}

TEST(RecipeTest, TestRemoveIngredientByName) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200), Ingredient("milk", 1)}, "Mix and fry.");
    EXPECT_EQ(recipe.get_ingredients().size(), 2);
    EXPECT_TRUE(recipe.remove_ingredient_by_name("flour"));
    EXPECT_EQ(recipe.get_ingredients().size(), 1);
    EXPECT_EQ(recipe.get_ingredients()[0].get_name(), "milk");
    EXPECT_EQ(recipe.get_ingredients()[0].get_quantity(), 1);
    EXPECT_FALSE(recipe.remove_ingredient_by_name("flour"));
    EXPECT_EQ(recipe.get_ingredients().size(), 1);
}

TEST(RecipeTest, TestRemoveIngredient) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200), Ingredient("milk", 1)}, "Mix and fry.");
    EXPECT_EQ(recipe.get_ingredients().size(), 2);
    EXPECT_TRUE(recipe.remove_ingredient(Ingredient("flour", 200)));
    EXPECT_EQ(recipe.get_ingredients().size(), 1);
    EXPECT_EQ(recipe.get_ingredients()[0].get_name(), "milk");
    EXPECT_EQ(recipe.get_ingredients()[0].get_quantity(), 1);
    EXPECT_FALSE(recipe.remove_ingredient(Ingredient("flour", 200)));
    EXPECT_EQ(recipe.get_ingredients().size(), 1);
}

TEST(RecipeTest, TestGetIngredientsQuantityNotMoreInputCount) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200), Ingredient("milk", 1)}, "Mix and fry.");
    EXPECT_EQ(recipe.get_ingredients_quantity_NotMore_input_count(200), 2);
    EXPECT_EQ(recipe.get_ingredients_quantity_NotMore_input_count(1), 1);
    EXPECT_EQ(recipe.get_ingredients_quantity_NotMore_input_count(0), 0);
}

TEST(RecipeTest, TestIsIngredientByName) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200), Ingredient("milk", 1)}, "Mix and fry.");
    EXPECT_TRUE(recipe.is_ingredient_by_name("flour"));
    EXPECT_FALSE(recipe.is_ingredient_by_name("sugar"));
}

TEST(RecipeTest, TestIsIngredient) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200), Ingredient("milk", 1)}, "Mix and fry.");
    EXPECT_TRUE(recipe.is_ingredient(Ingredient("flour", 200)));
    EXPECT_FALSE(recipe.is_ingredient(Ingredient("sugar", 200)));
}

TEST(RecipeTest, TestReplaceIngredientName) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200), Ingredient("milk", 1)}, "Mix and fry.");
    EXPECT_TRUE(recipe.replace_ingredient_name(Ingredient("flour", 200), "wheat flour"));
    EXPECT_TRUE(recipe.is_ingredient_by_name("wheat flour"));
    EXPECT_FALSE(recipe.is_ingredient_by_name("flour"));
    EXPECT_THROW({
        recipe.replace_ingredient_name(Ingredient("milk", 1), "wheat flour");
    }, std::invalid_argument);
    EXPECT_FALSE(recipe.replace_ingredient_name(Ingredient("sugar", 200), "salt"));
}

TEST(RecipeTest, TestReplaceIngredientQuantity) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("flour", 200), Ingredient("milk", 1)}, "Mix and fry.");
    EXPECT_EQ(recipe.get_ingredients()[0].get_quantity(), 200);
    EXPECT_TRUE(recipe.replace_ingredient_quantity(Ingredient("flour", 200), 300));
    EXPECT_EQ(recipe.get_ingredients()[0].get_quantity(), 300);
    EXPECT_TRUE(recipe.replace_ingredient_quantity(Ingredient("flour", 300), 300));
    EXPECT_EQ(recipe.get_ingredients()[0].get_quantity(), 300);
    EXPECT_FALSE(recipe.replace_ingredient_quantity(Ingredient("sugar", 200), 300));
}

TEST(RecipeTest, TestSortIngredientsByName) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("oat", 100), Ingredient("milk", 1), Ingredient("flour", 200)}, "Mix and fry.");
    recipe.sort_ingredients_by_name();
    EXPECT_EQ(recipe.get_ingredients()[0].get_name(), "flour");
    EXPECT_EQ(recipe.get_ingredients()[1].get_name(), "milk");
    EXPECT_EQ(recipe.get_ingredients()[2].get_name(), "oat");
    recipe.remove_ingredient_by_name("flour");
    recipe.sort_ingredients_by_name();
    EXPECT_EQ(recipe.get_ingredients()[0].get_name(), "milk");
    EXPECT_EQ(recipe.get_ingredients()[1].get_name(), "oat");
    recipe.remove_ingredient_by_name("milk");
    recipe.sort_ingredients_by_name();
    EXPECT_EQ(recipe.get_ingredients()[0].get_name(), "oat");
    recipe.remove_ingredient_by_name("oat");
    recipe.sort_ingredients_by_name();
    EXPECT_EQ(recipe.get_ingredients().size(), 0);
}

TEST(RecipeTest, TestSortIngredientsByQuantity) {
    Recipe recipe("Pancakes", "52h 30m", Difficulty::EASY, 4, {Ingredient("oat", 100), Ingredient("milk", 1), Ingredient("flour", 200)}, "Mix and fry.");
    recipe.sort_ingredients_by_quantity();
    EXPECT_EQ(recipe.get_ingredients()[0].get_quantity(), 1);
    EXPECT_EQ(recipe.get_ingredients()[1].get_quantity(), 100);
    EXPECT_EQ(recipe.get_ingredients()[2].get_quantity(), 200);
    recipe.remove_ingredient_by_name("milk");
    recipe.sort_ingredients_by_quantity();
    EXPECT_EQ(recipe.get_ingredients()[0].get_quantity(), 100);
    EXPECT_EQ(recipe.get_ingredients()[1].get_quantity(), 200);
    recipe.remove_ingredient_by_name("oat");
    recipe.sort_ingredients_by_quantity();
    EXPECT_EQ(recipe.get_ingredients()[0].get_quantity(), 200);
    recipe.remove_ingredient_by_name("flour");
    recipe.sort_ingredients_by_quantity();
    EXPECT_EQ(recipe.get_ingredients().size(), 0);
}
    