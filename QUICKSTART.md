# Quick Start Guide

## 🚀 Get Started in 3 Steps

### Step 1: Build the C++ Project

**On Windows:**
```bash
build_and_run.bat
```

**On Linux/Mac:**
```bash
chmod +x build_and_run.sh
./build_and_run.sh
```

**Manual build (all platforms):**
```bash
g++ -std=c++17 -Iinclude src/*.cpp -o inventory_app
./inventory_app
```

### Step 2: Review the Output

The application will run a comprehensive test suite demonstrating:
- ✅ Product CRUD operations
- ✅ Order management with inventory tracking
- ✅ Analytics and reporting
- ✅ Utility functions
- ✅ Business logic (order cancellation, inventory restoration)

### Step 3: Compare with Java Spring Boot

Use the output to verify your Java Spring Boot translation:
1. Save C++ output: `./inventory_app > cpp_results.txt`
2. Implement Java Spring Boot version (see TRANSLATION_GUIDE.md)
3. Run JUnit tests or call REST endpoints
4. Compare results using `expected_output.txt`

---

## 📋 Test Scenarios

### Scenario 1: Product Management
```
Operation: Add product "Laptop" ($999.99, qty: 10)
Expected: 
  - Product ID: 1
  - Total Value: $9999.90
  - In Stock: true
```

### Scenario 2: Order Processing
```
Operation: Create order with 2 Laptops
Expected:
  - Order Total: $1999.98
  - Laptop Inventory: 10 → 8
```

### Scenario 3: Order Cancellation
```
Operation: Cancel order from Scenario 2
Expected:
  - Laptop Inventory: 8 → 10 (restored)
  - Order Status: CANCELLED
```

---

## 🔍 Verification Points

| Test | C++ Value | Java Expected |
|------|-----------|---------------|
| Product total value | $9999.90 | `product.getTotalValue()` → 9999.90 |
| Order calculation | $2089.95 | `order.calculateTotal()` → 2089.95 |
| Inventory deduction | 10 → 8 | Product quantity: 8 |
| Total inventory | $6754.78 | Analytics endpoint: 6754.78 |

---

## 📁 Project Files

- **Headers (include/)**: Product.h, Order.h, InventoryService.h, Utils.h
- **Implementation (src/)**: Corresponding .cpp files
- **Main (src/main.cpp)**: Test suite with 5 comprehensive tests
- **Build files**: CMakeLists.txt, Makefile, build scripts

---

## ❓ Troubleshooting

**Problem**: `g++ not found`
- **Solution**: Install MinGW (Windows), gcc (Linux), or Xcode Command Line Tools (Mac)

**Problem**: Compilation errors
- **Solution**: Ensure C++17 support: `g++ --version` should be 5.0 or higher

**Problem**: Cannot run executable
- **Solution**: 
  - Windows: `.\inventory_app.exe`
  - Linux/Mac: `chmod +x inventory_app && ./inventory_app`

---

## 📚 Next Steps

1. ✅ Build and run C++ project
2. ✅ Review output and test results
3. ⬜ Read TRANSLATION_GUIDE.md
4. ⬜ Create Spring Boot project structure
5. ⬜ Implement Java models (Product, Order)
6. ⬜ Implement repositories (JPA)
7. ⬜ Implement service layer
8. ⬜ Create REST controllers
9. ⬜ Write JUnit tests
10. ⬜ Compare C++ vs Java results

---

## 🎯 Success Criteria

Your Java Spring Boot implementation is successful when:
- ✅ All API endpoints return correct JSON
- ✅ Calculations match C++ output (to 2 decimal places)
- ✅ Inventory management works (deduction/restoration)
- ✅ Validation prevents invalid operations
- ✅ Database persistence works correctly
- ✅ JUnit tests pass with expected values

---

## 📞 Support

For issues or questions:
1. Check `expected_output.txt` for reference values
2. Review `TRANSLATION_GUIDE.md` for detailed mapping
3. Compare your JSON responses with C++ JSON output

