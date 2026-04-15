#include <gtest/gtest.h>
#include "Ingredient.hpp"

TEST(IngredientTest, ConstructorValidData) {
	Ingredient ingredient("aloe");
	EXPECT_EQ(ingredient.get_name(), "aloe");
}

TEST(IngredientTest, ConstructorNotValidName) {
    EXPECT_THROW({
        Ingredient ingredient("   ");
    }, std::invalid_argument);
}
