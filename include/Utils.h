#ifndef UTILS_H
#define UTILS_H

#include <string>
#include <vector>

class Utils {
public:
    // String utilities
    static std::string toUpperCase(const std::string& str);
    static std::string toLowerCase(const std::string& str);
    static std::string trim(const std::string& str);
    static std::vector<std::string> split(const std::string& str, char delimiter);
    
    // Validation utilities
    static bool isValidPrice(double price);
    static bool isValidQuantity(int quantity);
    static bool isValidProductName(const std::string& name);
    
    // Formatting utilities
    static std::string formatCurrency(double amount);
    static std::string getCurrentTimestamp();
    
    // Math utilities
    static double calculateDiscount(double price, double percentage);
    static double calculateTax(double amount, double taxRate);
};

#endif // UTILS_H

