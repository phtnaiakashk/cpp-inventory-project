# Inventory Management System - C++ Project

A simple yet comprehensive inventory management system written in C++ that demonstrates object-oriented programming principles and can be easily translated to Java Spring Boot.

## Project Structure

```
cpp_inventory_project/
├── include/
│   ├── Product.h           # Product model with business logic
│   ├── Order.h             # Order and OrderItem models
│   ├── InventoryService.h  # Main service layer with CRUD operations
│   └── Utils.h             # Utility functions for string, validation, and formatting
├── src/
│   ├── Product.cpp
│   ├── Order.cpp
│   ├── InventoryService.cpp
│   ├── Utils.cpp
│   └── main.cpp            # Test suite demonstrating all features
├── CMakeLists.txt          # CMake build configuration
├── Makefile                # Alternative Make build configuration
└── README.md
```

## Features

### 1. Product Management
- Add, retrieve, update, and delete products
- Track product inventory (quantity, price, category)
- Calculate total inventory value
- JSON serialization support

### 2. Order Management
- Create orders with multiple items
- Add products to orders with quantity validation
- Complete or cancel orders
- Automatic inventory management (deduct on order, restore on cancellation)

### 3. Analytics
- Total inventory value calculation
- Product count by category
- Order summaries and totals

### 4. Utility Functions
- String manipulation (trim, uppercase, lowercase, split)
- Validation (price, quantity, product name)
- Formatting (currency, timestamps)
- Math utilities (discount, tax calculations)

## Building the Project

### Using CMake (Recommended for Windows)

```bash
mkdir build
cd build
cmake ..
cmake --build .
```

### Using Make (Linux/Mac)

```bash
make
```

### Using g++ directly

```bash
g++ -std=c++17 -Iinclude src/*.cpp -o inventory_app
```

## Running the Application

```bash
# On Windows
inventory_app.exe

# On Linux/Mac
./inventory_app
```

## Expected Output

The application runs a comprehensive test suite that demonstrates:

1. **Product Operations**
   - Adding products to inventory
   - Retrieving products by ID and category
   - JSON output for API-like responses

2. **Order Operations**
   - Creating orders for customers
   - Adding items with inventory validation
   - Order completion workflow

3. **Analytics**
   - Inventory value calculations
   - Category-based reporting

4. **Utility Functions**
   - String processing
   - Validation checks
   - Currency formatting

5. **Order Cancellation**
   - Inventory restoration on cancellation

## Translation to Java Spring Boot

This project is designed to be easily translatable to Java Spring Boot:

### Mapping Guide

| C++ Component | Java Spring Boot Equivalent |
|---------------|----------------------------|
| `Product.h/cpp` | `@Entity Product` class with JPA annotations |
| `Order.h/cpp` | `@Entity Order` and `@Embeddable OrderItem` |
| `InventoryService.h/cpp` | `@Service InventoryService` with `@Autowired` repositories |
| `Utils.h/cpp` | Utility class with static methods |
| `main.cpp` test functions | JUnit test cases or `@RestController` endpoints |

### Spring Boot Project Structure

```
src/main/java/com/inventory/
├── model/
│   ├── Product.java
│   ├── Order.java
│   └── OrderItem.java
├── repository/
│   ├── ProductRepository.java
│   └── OrderRepository.java
├── service/
│   ├── InventoryService.java
│   └── Utils.java
├── controller/
│   └── InventoryController.java
└── InventoryApplication.java
```

### Key Spring Boot Features to Add

1. **REST API Endpoints**
   ```java
   @GetMapping("/api/products")
   @PostMapping("/api/products")
   @GetMapping("/api/orders/{id}")
   @PostMapping("/api/orders")
   ```

2. **Database Persistence**
   - Use JPA/Hibernate for data persistence
   - H2 or PostgreSQL for database

3. **Exception Handling**
   - `@ControllerAdvice` for global exception handling
   - Custom exceptions (e.g., `InsufficientStockException`)

4. **Validation**
   - Bean Validation annotations (`@NotNull`, `@Min`, `@Max`)

## Testing

### Manual Testing

Run the application and verify:
- All products are created with correct data
- Orders calculate totals correctly
- Inventory updates when orders are placed/cancelled
- Validation works (negative prices, insufficient stock)

### Automated Testing (Future)

Create unit tests for:
- Product calculations (total value, stock checks)
- Order total calculations
- Inventory deduction/restoration
- Utility function outputs

### Comparing C++ vs Java Results

1. Run the C++ application and save output
2. Implement equivalent Spring Boot application
3. Call REST endpoints with same test data
4. Compare JSON responses and calculations

### Example Test Cases

**Test 1: Create Product**
- Input: `Product("Laptop", "Electronics", 999.99, 10)`
- Expected: Total value = $9999.90, In stock = true

**Test 2: Create Order**
- Input: Order with 2 Laptops ($999.99 each)
- Expected: Total = $1999.98, Inventory reduced by 2

**Test 3: Cancel Order**
- Input: Cancel order from Test 2
- Expected: Inventory restored to original quantity

## License

This is a demonstration project for code conversion purposes.

## Notes for Translation

- C++ pointers (`Product*`) → Java references (`Product`)
- C++ `std::map` → Java `HashMap` or JPA repositories
- C++ `std::vector` → Java `List<T>`
- C++ manual memory management → Java automatic garbage collection
- C++ `std::string` → Java `String`
- Console output → REST API responses in JSON

