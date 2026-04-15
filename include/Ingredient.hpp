#pragma once
#include <string>

class Ingredient {
    private:
        std::string name;
        int quantity;
        // validation
        static void validate_name(const std::string& val, const std::string& field_name);
        static void validate_quantity(int val);
    public:
        Ingredient(const std::string& name, int quantity);
        // getters
        std::string get_name() const;
        int get_quantity() const;
        // setters
        void set_name(const std::string& new_val);
        void set_quantity(int quantity);
};