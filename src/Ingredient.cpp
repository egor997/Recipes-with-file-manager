#include "Ingredient.hpp"
#include <string>
#include <stdexcept>

// validators
void Ingredient::validate_name(const std::string& val, const std::string& field_name) {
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


// constructor
Ingredient::Ingredient(const std::string& n_name)
{
    validate_name(n_name, "Ingredient's name");
    name = n_name;
}

// setters
void Ingredient::set_name(const std::string& n_name) {
    validate_name(n_name, "Ingredient's name");
    name = n_name;
}

// getters
std::string Ingredient::get_name() const {
    return name;
}