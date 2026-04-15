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

void Ingredient::validate_quantity(int val) {
    if (val < 1) {
        throw std::out_of_range("Quantity of ingredient can't be 0 or negative");
    }
}

// constructor
Ingredient::Ingredient(const std::string& name, int quantity)
{
    validate_name(name, "Ingredient's name");
    validate_quantity(quantity);
    this -> name = name;
    this -> quantity = quantity;
}

// setters
void Ingredient::set_name(const std::string& name) {
    validate_name(name, "Ingredient's name");
    this -> name = name;
}

void Ingredient::set_quantity(int quantity) {
    validate_quantity(quantity);
    this -> quantity = quantity;
}

// getters
std::string Ingredient::get_name() const {
    return name;
}

int Ingredient::get_quantity() const {
    return quantity;
}