#pragma once
#include <string>
#include <vector>
#include "Ingredient.hpp"

// Przepis kulinarny charakteryzuje się nazwą, czasem przygotowania potrawy, stopniem trudności 
// (łatwy, średni, trudny), liczbą porcji gotowej potrawy oraz zestawem składników potrawy i opisem 
// sposobu jej przygotowania. Każdy składnik jest reprezentowany przez nazwę i ilość potrzebną w 
// danym przepisie. Możliwe jest sprawdzenie, czy dany składnik występuje w przepisie, edycja 
// zestawu składników (dodanie nowych bez możliwości wprowadzania duplikatów, usuwanie i 
// modyfikacja istniejących składników), sprawdzenie liczby składników o niezbędnej ilości nie 
// większej niż dana oraz sortowanie składników wg nazw i wg ilości potrzebnych do realizacji 
// przepisu.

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
    public:

};