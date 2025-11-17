#ifndef PRODUCT_H
#define PRODUCT_H

#include <string>
#include <iostream>

class Product {
private:
    int id;
    std::string name;
    std::string category;
    double price;
    int quantity;

public:
    Product();
    Product(int id, const std::string& name, const std::string& category, double price, int quantity);
    
    // Getters
    int getId() const;
    std::string getName() const;
    std::string getCategory() const;
    double getPrice() const;
    int getQuantity() const;
    
    // Setters
    void setId(int id);
    void setName(const std::string& name);
    void setCategory(const std::string& category);
    void setPrice(double price);
    void setQuantity(int quantity);
    
    // Business methods
    bool isInStock() const;
    double getTotalValue() const;
    void updateQuantity(int change);
    
    // Display
    void display() const;
    std::string toJson() const;
};

#endif // PRODUCT_H

