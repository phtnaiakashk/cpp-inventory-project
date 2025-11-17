#ifndef INVENTORY_SERVICE_H
#define INVENTORY_SERVICE_H

#include "Product.h"
#include "Order.h"
#include <vector>
#include <string>
#include <map>

class InventoryService {
private:
    std::map<int, Product> products;
    std::map<int, Order> orders;
    int nextProductId;
    int nextOrderId;

public:
    InventoryService();
    
    // Product operations
    Product* addProduct(const std::string& name, const std::string& category, double price, int quantity);
    Product* getProduct(int id);
    std::vector<Product> getAllProducts();
    std::vector<Product> getProductsByCategory(const std::string& category);
    bool updateProductQuantity(int id, int quantity);
    bool deleteProduct(int id);
    
    // Order operations
    Order* createOrder(const std::string& customerName);
    bool addItemToOrder(int orderId, int productId, int quantity);
    Order* getOrder(int id);
    std::vector<Order> getAllOrders();
    bool completeOrder(int orderId);
    bool cancelOrder(int orderId);
    
    // Analytics
    double getTotalInventoryValue();
    int getTotalProductCount();
    std::map<std::string, int> getProductCountByCategory();
    
    // Display
    void displayAllProducts();
    void displayAllOrders();
};

#endif // INVENTORY_SERVICE_H

