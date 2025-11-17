#include "../include/InventoryService.h"
#include "../include/Utils.h"
#include <iostream>
#include <iomanip>

void printSeparator() {
    std::cout << "\n" << std::string(60, '=') << "\n" << std::endl;
}

void testProductOperations(InventoryService& service) {
    std::cout << "TEST 1: Product Operations" << std::endl;
    printSeparator();
    
    // Add products
    service.addProduct("Laptop", "Electronics", 999.99, 10);
    service.addProduct("Mouse", "Electronics", 29.99, 50);
    service.addProduct("Keyboard", "Electronics", 79.99, 30);
    service.addProduct("Desk Chair", "Furniture", 199.99, 15);
    service.addProduct("Desk Lamp", "Furniture", 49.99, 25);
    
    std::cout << "Added 5 products to inventory" << std::endl;
    service.displayAllProducts();
    
    // Get product by ID
    std::cout << "\nRetrieving product ID 1:" << std::endl;
    Product* laptop = service.getProduct(1);
    if (laptop) {
        laptop->display();
        std::cout << "JSON: " << laptop->toJson() << std::endl;
    }
    
    // Get products by category
    std::cout << "\nProducts in Electronics category:" << std::endl;
    auto electronics = service.getProductsByCategory("Electronics");
    for (auto& product : electronics) {
        product.display();
    }
}

void testOrderOperations(InventoryService& service) {
    printSeparator();
    std::cout << "TEST 2: Order Operations" << std::endl;
    printSeparator();
    
    // Create order 1
    Order* order1 = service.createOrder("John Doe");
    if (order1) {
        std::cout << "Created order #" << order1->getId() << " for " << order1->getCustomerName() << std::endl;
        
        service.addItemToOrder(order1->getId(), 1, 2);  // 2 Laptops
        service.addItemToOrder(order1->getId(), 2, 3);  // 3 Mice
        
        order1->display();
        std::cout << "JSON: " << order1->toJson() << std::endl;
    }
    
    // Create order 2
    Order* order2 = service.createOrder("Jane Smith");
    if (order2) {
        std::cout << "\nCreated order #" << order2->getId() << " for " << order2->getCustomerName() << std::endl;
        
        service.addItemToOrder(order2->getId(), 4, 1);  // 1 Desk Chair
        service.addItemToOrder(order2->getId(), 5, 2);  // 2 Desk Lamps
        
        order2->display();
    }
    
    // Complete first order
    std::cout << "\nCompleting order #1..." << std::endl;
    service.completeOrder(1);
    
    service.displayAllOrders();
}

void testAnalytics(InventoryService& service) {
    printSeparator();
    std::cout << "TEST 3: Analytics" << std::endl;
    printSeparator();
    
    double totalValue = service.getTotalInventoryValue();
    int totalCount = service.getTotalProductCount();
    
    std::cout << "Total Inventory Value: " << Utils::formatCurrency(totalValue) << std::endl;
    std::cout << "Total Product Count: " << totalCount << " items" << std::endl;
    
    std::cout << "\nProducts by Category:" << std::endl;
    auto categoryCount = service.getProductCountByCategory();
    for (const auto& pair : categoryCount) {
        std::cout << "  " << pair.first << ": " << pair.second << " items" << std::endl;
    }
}

void testUtilities() {
    printSeparator();
    std::cout << "TEST 4: Utility Functions" << std::endl;
    printSeparator();
    
    std::string testStr = "  Hello World  ";
    std::cout << "Original: '" << testStr << "'" << std::endl;
    std::cout << "Trimmed: '" << Utils::trim(testStr) << "'" << std::endl;
    std::cout << "Uppercase: '" << Utils::toUpperCase(Utils::trim(testStr)) << "'" << std::endl;
    std::cout << "Lowercase: '" << Utils::toLowerCase(Utils::trim(testStr)) << "'" << std::endl;
    
    double price = 100.0;
    std::cout << "\nPrice calculations:" << std::endl;
    std::cout << "Original price: " << Utils::formatCurrency(price) << std::endl;
    std::cout << "After 20% discount: " << Utils::formatCurrency(Utils::calculateDiscount(price, 20.0)) << std::endl;
    std::cout << "Tax (8%): " << Utils::formatCurrency(Utils::calculateTax(price, 8.0)) << std::endl;
    
    std::cout << "\nCurrent timestamp: " << Utils::getCurrentTimestamp() << std::endl;
    
    std::cout << "\nValidation tests:" << std::endl;
    std::cout << "Is 'AB' valid product name? " << (Utils::isValidProductName("AB") ? "Yes" : "No") << std::endl;
    std::cout << "Is 'A' valid product name? " << (Utils::isValidProductName("A") ? "Yes" : "No") << std::endl;
    std::cout << "Is price -10 valid? " << (Utils::isValidPrice(-10.0) ? "Yes" : "No") << std::endl;
    std::cout << "Is quantity -5 valid? " << (Utils::isValidQuantity(-5) ? "Yes" : "No") << std::endl;
}

void testOrderCancellation(InventoryService& service) {
    printSeparator();
    std::cout << "TEST 5: Order Cancellation (Inventory Restoration)" << std::endl;
    printSeparator();
    
    std::cout << "Inventory before order:" << std::endl;
    Product* keyboard = service.getProduct(3);
    if (keyboard) {
        std::cout << "Keyboard quantity: " << keyboard->getQuantity() << std::endl;
    }
    
    Order* order3 = service.createOrder("Bob Johnson");
    if (order3) {
        std::cout << "\nCreating and then cancelling order #" << order3->getId() << std::endl;
        service.addItemToOrder(order3->getId(), 3, 5);  // 5 Keyboards
        
        order3->display();
        
        std::cout << "\nKeyboard quantity after order: " << keyboard->getQuantity() << std::endl;
        
        std::cout << "\nCancelling order..." << std::endl;
        service.cancelOrder(order3->getId());
        
        std::cout << "Keyboard quantity after cancellation: " << keyboard->getQuantity() << std::endl;
    }
}

int main() {
    std::cout << "\n";
    std::cout << "╔════════════════════════════════════════════════════════════╗" << std::endl;
    std::cout << "║     INVENTORY MANAGEMENT SYSTEM - TEST SUITE              ║" << std::endl;
    std::cout << "╚════════════════════════════════════════════════════════════╝" << std::endl;
    
    InventoryService service;
    
    // Run all tests
    testProductOperations(service);
    testOrderOperations(service);
    testAnalytics(service);
    testUtilities();
    testOrderCancellation(service);
    
    printSeparator();
    std::cout << "All tests completed successfully!" << std::endl;
    std::cout << "Timestamp: " << Utils::getCurrentTimestamp() << std::endl;
    printSeparator();
    
    return 0;
}

