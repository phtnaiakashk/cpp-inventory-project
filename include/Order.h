#ifndef ORDER_H
#define ORDER_H

#include <string>
#include <vector>
#include <ctime>

class OrderItem {
public:
    int productId;
    std::string productName;
    int quantity;
    double unitPrice;
    
    OrderItem(int prodId, const std::string& prodName, int qty, double price);
    double getSubtotal() const;
    std::string toJson() const;
};

class Order {
private:
    int id;
    std::string customerName;
    std::vector<OrderItem> items;
    std::string status;
    std::time_t orderDate;

public:
    Order();
    Order(int id, const std::string& customerName);
    
    // Getters
    int getId() const;
    std::string getCustomerName() const;
    std::string getStatus() const;
    const std::vector<OrderItem>& getItems() const;
    
    // Setters
    void setStatus(const std::string& status);
    
    // Business methods
    void addItem(const OrderItem& item);
    double calculateTotal() const;
    int getTotalItems() const;
    void display() const;
    std::string toJson() const;
};

#endif // ORDER_H

