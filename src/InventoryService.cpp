#include "../include/InventoryService.h"
#include <iostream>

InventoryService::InventoryService() : nextProductId(1), nextOrderId(1) {}

// Product operations
Product* InventoryService::addProduct(const std::string& name, const std::string& category, double price, int quantity) {
    Product product(nextProductId, name, category, price, quantity);
    products[nextProductId] = product;
    nextProductId++;
    return &products[nextProductId - 1];
}

Product* InventoryService::getProduct(int id) {
    auto it = products.find(id);
    if (it != products.end()) {
        return &it->second;
    }
    return nullptr;
}

std::vector<Product> InventoryService::getAllProducts() {
    std::vector<Product> result;
    for (auto& pair : products) {
        result.push_back(pair.second);
    }
    return result;
}

std::vector<Product> InventoryService::getProductsByCategory(const std::string& category) {
    std::vector<Product> result;
    for (auto& pair : products) {
        if (pair.second.getCategory() == category) {
            result.push_back(pair.second);
        }
    }
    return result;
}

bool InventoryService::updateProductQuantity(int id, int quantity) {
    Product* product = getProduct(id);
    if (product) {
        product->setQuantity(quantity);
        return true;
    }
    return false;
}

bool InventoryService::deleteProduct(int id) {
    return products.erase(id) > 0;
}

// Order operations
Order* InventoryService::createOrder(const std::string& customerName) {
    Order order(nextOrderId, customerName);
    orders[nextOrderId] = order;
    nextOrderId++;
    return &orders[nextOrderId - 1];
}

bool InventoryService::addItemToOrder(int orderId, int productId, int quantity) {
    Order* order = getOrder(orderId);
    Product* product = getProduct(productId);
    
    if (!order || !product) {
        return false;
    }
    
    if (product->getQuantity() < quantity) {
        std::cout << "Error: Insufficient stock for product " << product->getName() << std::endl;
        return false;
    }
    
    OrderItem item(productId, product->getName(), quantity, product->getPrice());
    order->addItem(item);
    product->updateQuantity(-quantity);
    
    return true;
}

Order* InventoryService::getOrder(int id) {
    auto it = orders.find(id);
    if (it != orders.end()) {
        return &it->second;
    }
    return nullptr;
}

std::vector<Order> InventoryService::getAllOrders() {
    std::vector<Order> result;
    for (auto& pair : orders) {
        result.push_back(pair.second);
    }
    return result;
}

bool InventoryService::completeOrder(int orderId) {
    Order* order = getOrder(orderId);
    if (order && order->getStatus() == "PENDING") {
        order->setStatus("COMPLETED");
        return true;
    }
    return false;
}

bool InventoryService::cancelOrder(int orderId) {
    Order* order = getOrder(orderId);
    if (order && order->getStatus() == "PENDING") {
        // Restore inventory
        for (const auto& item : order->getItems()) {
            Product* product = getProduct(item.productId);
            if (product) {
                product->updateQuantity(item.quantity);
            }
        }
        order->setStatus("CANCELLED");
        return true;
    }
    return false;
}

// Analytics
double InventoryService::getTotalInventoryValue() {
    double total = 0.0;
    for (auto& pair : products) {
        total += pair.second.getTotalValue();
    }
    return total;
}

int InventoryService::getTotalProductCount() {
    int total = 0;
    for (auto& pair : products) {
        total += pair.second.getQuantity();
    }
    return total;
}

std::map<std::string, int> InventoryService::getProductCountByCategory() {
    std::map<std::string, int> categoryCount;
    for (auto& pair : products) {
        categoryCount[pair.second.getCategory()] += pair.second.getQuantity();
    }
    return categoryCount;
}

// Display
void InventoryService::displayAllProducts() {
    std::cout << "\n=== All Products ===" << std::endl;
    for (auto& pair : products) {
        pair.second.display();
    }
}

void InventoryService::displayAllOrders() {
    std::cout << "\n=== All Orders ===" << std::endl;
    for (auto& pair : orders) {
        pair.second.display();
    }
}

