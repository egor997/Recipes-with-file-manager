#pragma once
#include <string>

class Ingredient {
    private:
        std::string name;
        static void validate_name(const std::string& val, const std::string& field_name);
    public:
        Ingredient(const std::string& n_name);
        std::string get_name() const;
        void set_name(const std::string& new_val);
};