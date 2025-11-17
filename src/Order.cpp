#include "../include/Order.h"
#include <iostream>
#include <sstream>
#include <iomanip>

// OrderItem implementation
OrderItem::OrderItem(int prodId, const std::string& prodName, int qty, double price)
    : productId(prodId), productName(prodName), quantity(qty), unitPrice(price) {}

double OrderItem::getSubtotal() const {
    return quantity * unitPrice;
}

std::string OrderItem::toJson() const {
    std::ostringstream oss;
    oss << "{\"productId\":" << productId
        << ",\"productName\":\"" << productName << "\""
        << ",\"quantity\":" << quantity
        << ",\"unitPrice\":" << std::fixed << std::setprecision(2) << unitPrice
        << ",\"subtotal\":" << std::fixed << std::setprecision(2) << getSubtotal()
        << "}";
    return oss.str();
}

// Order implementation
Order::Order() : id(0), customerName(""), status("PENDING") {
    orderDate = std::time(nullptr);
}

Order::Order(int id, const std::string& customerName)
    : id(id), customerName(customerName), status("PENDING") {
    orderDate = std::time(nullptr);
}

int Order::getId() const { return id; }
std::string Order::getCustomerName() const { return customerName; }
std::string Order::getStatus() const { return status; }
const std::vector<OrderItem>& Order::getItems() const { return items; }

void Order::setStatus(const std::string& status) {
    this->status = status;
}

void Order::addItem(const OrderItem& item) {
    items.push_back(item);
}

double Order::calculateTotal() const {
    double total = 0.0;
    for (const auto& item : items) {
        total += item.getSubtotal();
    }
    return total;
}

int Order::getTotalItems() const {
    int total = 0;
    for (const auto& item : items) {
        total += item.quantity;
    }
    return total;
}

void Order::display() const {
    std::cout << "\n=== Order #" << id << " ===" << std::endl;
    std::cout << "Customer: " << customerName << std::endl;
    std::cout << "Status: " << status << std::endl;
    std::cout << "Items:" << std::endl;
    for (const auto& item : items) {
        std::cout << "  - " << item.productName 
                  << " (x" << item.quantity << ") @ $" 
                  << std::fixed << std::setprecision(2) << item.unitPrice 
                  << " = $" << item.getSubtotal() << std::endl;
    }
    std::cout << "Total: $" << std::fixed << std::setprecision(2) << calculateTotal() << std::endl;
}

std::string Order::toJson() const {
    std::ostringstream oss;
    oss << "{\"id\":" << id
        << ",\"customerName\":\"" << customerName << "\""
        << ",\"status\":\"" << status << "\""
        << ",\"totalItems\":" << getTotalItems()
        << ",\"total\":" << std::fixed << std::setprecision(2) << calculateTotal()
        << ",\"items\":[";
    
    for (size_t i = 0; i < items.size(); ++i) {
        oss << items[i].toJson();
        if (i < items.size() - 1) oss << ",";
    }
    oss << "]}";
    return oss.str();
}

