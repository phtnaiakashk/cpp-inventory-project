#include "../include/Utils.h"
#include <algorithm>
#include <sstream>
#include <iomanip>
#include <ctime>

// String utilities
std::string Utils::toUpperCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::toupper);
    return result;
}

std::string Utils::toLowerCase(const std::string& str) {
    std::string result = str;
    std::transform(result.begin(), result.end(), result.begin(), ::tolower);
    return result;
}

std::string Utils::trim(const std::string& str) {
    size_t first = str.find_first_not_of(" \t\n\r");
    if (first == std::string::npos) return "";
    size_t last = str.find_last_not_of(" \t\n\r");
    return str.substr(first, (last - first + 1));
}

std::vector<std::string> Utils::split(const std::string& str, char delimiter) {
    std::vector<std::string> tokens;
    std::stringstream ss(str);
    std::string token;
    while (std::getline(ss, token, delimiter)) {
        tokens.push_back(token);
    }
    return tokens;
}

// Validation utilities
bool Utils::isValidPrice(double price) {
    return price >= 0.0;
}

bool Utils::isValidQuantity(int quantity) {
    return quantity >= 0;
}

bool Utils::isValidProductName(const std::string& name) {
    return !name.empty() && name.length() >= 2 && name.length() <= 100;
}

// Formatting utilities
std::string Utils::formatCurrency(double amount) {
    std::ostringstream oss;
    oss << "$" << std::fixed << std::setprecision(2) << amount;
    return oss.str();
}

std::string Utils::getCurrentTimestamp() {
    std::time_t now = std::time(nullptr);
    char buffer[100];
    std::strftime(buffer, sizeof(buffer), "%Y-%m-%d %H:%M:%S", std::localtime(&now));
    return std::string(buffer);
}

// Math utilities
double Utils::calculateDiscount(double price, double percentage) {
    if (percentage < 0.0 || percentage > 100.0) {
        return price;
    }
    return price * (1.0 - percentage / 100.0);
}

double Utils::calculateTax(double amount, double taxRate) {
    return amount * (taxRate / 100.0);
}

