#include <gtest/gtest.h>
#include "Ingredient.hpp"

TEST(IngredientTest, ConstructorValidData) {
	Ingredient ingredient("aloe", 2);
	EXPECT_EQ(ingredient.get_name(), "aloe");
    EXPECT_EQ(ingredient.get_quantity(), 2);
}

TEST(IngredientTest, ConstructorInvalidName) {
    EXPECT_THROW({
        Ingredient ingredient("   ", 100);
    }, std::invalid_argument);
}

TEST(IngredientTest, ConstructorZeroQuantity) {
    EXPECT_THROW({
        Ingredient ingredient("Aloe", 0);
    }, std::out_of_range);
}

TEST(IngredientTest, ConstructorNegativeQuantity) {
    EXPECT_THROW({
        Ingredient ingredient("Aloe", -5);
    }, std::out_of_range);
}

TEST(IngredientTest, TestSetters) {
	Ingredient ingredient("aloe", 2);
    ingredient.set_name("pomelo");
    ingredient.set_quantity(5);
	EXPECT_EQ(ingredient.get_name(), "pomelo");
    EXPECT_EQ(ingredient.get_quantity(), 5);
}

TEST(IngredientTest, InvalidSetterName) {
    Ingredient ingredient("slavic", 100);
    EXPECT_THROW({
        ingredient.set_name("");
    }, std::invalid_argument);
}

TEST(IngredientTest, InvalidSetterQuantity) {
    Ingredient ingredient("slavic", 100);
    EXPECT_THROW({
        ingredient.set_quantity(0);
    }, std::out_of_range);
}