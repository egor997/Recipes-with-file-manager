find_package(GTest REQUIRED)

add_executable(test_file_manager
    test_file_manager.cpp
)

target_link_libraries(test_file_manager
    recipe_lib
    GTest::gtest
    GTest::gtest_main
    pthread
)

add_test(NAME FileManagerTest COMMAND test_file_manager)

add_executable(test_recipe
    test_recipe.cpp
)

target_link_libraries(test_recipe
    recipe_lib
    GTest::gtest
    GTest::gtest_main
    pthread
)

add_test(NAME RecipeTest COMMAND test_recipe)

add_executable(test_ingredient
    test_ingredient.cpp
)

target_link_libraries(test_ingredient
    recipe_lib
    GTest::gtest
    GTest::gtest_main
    pthread
)

add_test(NAME IngredientTest COMMAND test_ingredient)


add_executable(run_all_tests
    test_file_manager.cpp
    test_recipe.cpp
    test_ingredient.cpp
)

target_link_libraries(run_all_tests
    recipe_lib
    GTest::gtest
    GTest::gtest_main
    pthread
)

add_test(NAME AllTests COMMAND run_all_tests)