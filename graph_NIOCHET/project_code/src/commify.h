#pragma once
#include <iostream>
#include <string>
#include <sstream>

class Commify {
private:
    int64_t value;
    
public:
    explicit Commify(int64_t val) : value(val) {}
    
    // Ajoutez cette méthode pour conversion en string
    std::string str() const {
        std::string num = std::to_string(value);
        std::string result;
        
        int n = num.length();
        int separator = 0;
        
        // Parcourir la string à l'envers pour ajouter les virgules
        for (int i = n - 1; i >= 0; i--) {
            result = num[i] + result;
            separator++;
            if (separator == 3 && i > 0) {
                result = "," + result;
                separator = 0;
            }
        }
        
        return result;
    }
    
    friend std::ostream& operator<<(std::ostream &os, const Commify &c) {
        return os << c.str();
    }
};