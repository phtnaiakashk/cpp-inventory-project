#include "../include/Product.h"
#include <sstream>
#include <iomanip>

Product::Product() : id(0), name(""), category(""), price(0.0), quantity(0) {}

Product::Product(int id, const std::string& name, const std::string& category, double price, int quantity)
    : id(id), name(name), category(category), price(price), quantity(quantity) {}

// Getters
int Product::getId() const { return id; }
std::string Product::getName() const { return name; }
std::string Product::getCategory() const { return category; }
double Product::getPrice() const { return price; }
int Product::getQuantity() const { return quantity; }

// Setters
void Product::setId(int id) { this->id = id; }
void Product::setName(const std::string& name) { this->name = name; }
void Product::setCategory(const std::string& category) { this->category = category; }
void Product::setPrice(double price) { this->price = price; }
void Product::setQuantity(int quantity) { this->quantity = quantity; }

// Business methods
bool Product::isInStock() const {
    return quantity > 0;
}

double Product::getTotalValue() const {
    return price * quantity;
}

void Product::updateQuantity(int change) {
    quantity += change;
    if (quantity < 0) {
        quantity = 0;
    }
}

void Product::display() const {
    std::cout << "Product [ID: " << id 
              << ", Name: " << name 
              << ", Category: " << category 
              << ", Price: $" << std::fixed << std::setprecision(2) << price 
              << ", Quantity: " << quantity << "]" << std::endl;
}

std::string Product::toJson() const {
    std::ostringstream oss;
    oss << "{\"id\":" << id 
        << ",\"name\":\"" << name << "\""
        << ",\"category\":\"" << category << "\""
        << ",\"price\":" << std::fixed << std::setprecision(2) << price
        << ",\"quantity\":" << quantity
        << ",\"inStock\":" << (isInStock() ? "true" : "false")
        << ",\"totalValue\":" << std::fixed << std::setprecision(2) << getTotalValue()
        << "}";
    return oss.str();
}

