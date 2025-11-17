# Test Comparison Template - C++ vs Java Spring Boot

Use this template to verify your Java Spring Boot implementation matches the C++ version.

## Setup

### C++ Output
```bash
cd cpp_inventory_project
./inventory_app > cpp_results.txt
```

### Java Spring Boot
```bash
cd inventory-spring-boot
mvn spring-boot:run
```

---

## Test 1: Product Creation

### C++ Expected Output
```
Product [ID: 1, Name: Laptop, Category: Electronics, Price: $999.99, Quantity: 10]
JSON: {"id":1,"name":"Laptop","category":"Electronics","price":999.99,"quantity":10,"inStock":true,"totalValue":9999.90}
```

### Java Spring Boot Test

**JUnit Test:**
```java
@Test
void testProductCreation() {
    Product product = inventoryService.addProduct("Laptop", "Electronics", 999.99, 10);
    
    assertEquals(1L, product.getId());
    assertEquals("Laptop", product.getName());
    assertEquals("Electronics", product.getCategory());
    assertEquals(999.99, product.getPrice(), 0.01);
    assertEquals(10, product.getQuantity());
    assertTrue(product.isInStock());
    assertEquals(9999.90, product.getTotalValue(), 0.01);
}
```

**REST API Test:**
```bash
# Create product
curl -X POST http://localhost:8080/api/products \
  -H "Content-Type: application/json" \
  -d '{
    "name": "Laptop",
    "category": "Electronics",
    "price": 999.99,
    "quantity": 10
  }'

# Expected Response:
{
  "id": 1,
  "name": "Laptop",
  "category": "Electronics",
  "price": 999.99,
  "quantity": 10,
  "inStock": true,
  "totalValue": 9999.90
}
```

**✅ Verification:**
- [ ] ID is auto-generated
- [ ] All fields match
- [ ] `inStock` = true (quantity > 0)
- [ ] `totalValue` = 9999.90 (999.99 × 10)

---

## Test 2: Order with Multiple Items

### C++ Expected Output
```
Order #1
Customer: John Doe
Status: PENDING
Items:
  - Laptop (x2) @ $999.99 = $1999.98
  - Mouse (x3) @ $29.99 = $89.97
Total: $2089.95
```

### Java Spring Boot Test

**JUnit Test:**
```java
@Test
void testOrderCreation() {
    // Create products
    Product laptop = inventoryService.addProduct("Laptop", "Electronics", 999.99, 10);
    Product mouse = inventoryService.addProduct("Mouse", "Electronics", 29.99, 50);
    
    // Create order
    Order order = inventoryService.createOrder("John Doe");
    inventoryService.addItemToOrder(order.getId(), laptop.getId(), 2);
    inventoryService.addItemToOrder(order.getId(), mouse.getId(), 3);
    
    // Refresh order
    order = inventoryService.getOrder(order.getId()).get();
    
    // Verify
    assertEquals("John Doe", order.getCustomerName());
    assertEquals("PENDING", order.getStatus());
    assertEquals(2, order.getItems().size());
    assertEquals(5, order.getTotalItems());
    assertEquals(2089.95, order.calculateTotal(), 0.01);
    
    // Verify inventory deduction
    laptop = inventoryService.getProduct(laptop.getId()).get();
    mouse = inventoryService.getProduct(mouse.getId()).get();
    assertEquals(8, laptop.getQuantity());  // 10 - 2
    assertEquals(47, mouse.getQuantity());  // 50 - 3
}
```

**REST API Test:**
```bash
# 1. Create products (IDs will be 1 and 2)
curl -X POST http://localhost:8080/api/products \
  -H "Content-Type: application/json" \
  -d '{"name":"Laptop","category":"Electronics","price":999.99,"quantity":10}'

curl -X POST http://localhost:8080/api/products \
  -H "Content-Type: application/json" \
  -d '{"name":"Mouse","category":"Electronics","price":29.99,"quantity":50}'

# 2. Create order
curl -X POST http://localhost:8080/api/orders \
  -H "Content-Type: application/json" \
  -d '{"customerName":"John Doe"}'
# Returns: {"id":1,...}

# 3. Add items to order
curl -X POST http://localhost:8080/api/orders/1/items \
  -H "Content-Type: application/json" \
  -d '{"productId":1,"quantity":2}'

curl -X POST http://localhost:8080/api/orders/1/items \
  -H "Content-Type: application/json" \
  -d '{"productId":2,"quantity":3}'

# 4. Get order details
curl http://localhost:8080/api/orders/1

# Expected Response:
{
  "id": 1,
  "customerName": "John Doe",
  "status": "PENDING",
  "totalItems": 5,
  "total": 2089.95,
  "items": [
    {
      "productId": 1,
      "productName": "Laptop",
      "quantity": 2,
      "unitPrice": 999.99,
      "subtotal": 1999.98
    },
    {
      "productId": 2,
      "productName": "Mouse",
      "quantity": 3,
      "unitPrice": 29.99,
      "subtotal": 89.97
    }
  ]
}
```

**✅ Verification:**
- [ ] Order total = 2089.95
- [ ] Total items = 5 (2 + 3)
- [ ] Laptop quantity: 10 → 8
- [ ] Mouse quantity: 50 → 47
- [ ] Each item has correct subtotal

---

## Test 3: Order Cancellation (Inventory Restoration)

### C++ Expected Output
```
Keyboard quantity before order: 30
Keyboard quantity after order: 25
Keyboard quantity after cancellation: 30
```

### Java Spring Boot Test

**JUnit Test:**
```java
@Test
void testOrderCancellation() {
    // Create product
    Product keyboard = inventoryService.addProduct("Keyboard", "Electronics", 79.99, 30);
    assertEquals(30, keyboard.getQuantity());
    
    // Create and place order
    Order order = inventoryService.createOrder("Bob Johnson");
    inventoryService.addItemToOrder(order.getId(), keyboard.getId(), 5);
    
    // Check inventory after order
    keyboard = inventoryService.getProduct(keyboard.getId()).get();
    assertEquals(25, keyboard.getQuantity());
    
    // Cancel order
    inventoryService.cancelOrder(order.getId());
    
    // Verify inventory restored
    keyboard = inventoryService.getProduct(keyboard.getId()).get();
    order = inventoryService.getOrder(order.getId()).get();
    
    assertEquals(30, keyboard.getQuantity());  // Restored
    assertEquals("CANCELLED", order.getStatus());
}
```

**REST API Test:**
```bash
# 1. Create keyboard
curl -X POST http://localhost:8080/api/products \
  -H "Content-Type: application/json" \
  -d '{"name":"Keyboard","category":"Electronics","price":79.99,"quantity":30}'
# Returns: {"id":1,"quantity":30}

# 2. Check initial quantity
curl http://localhost:8080/api/products/1
# {"id":1,"quantity":30}

# 3. Create order with 5 keyboards
curl -X POST http://localhost:8080/api/orders \
  -H "Content-Type: application/json" \
  -d '{"customerName":"Bob Johnson"}'
# Returns: {"id":1}

curl -X POST http://localhost:8080/api/orders/1/items \
  -H "Content-Type: application/json" \
  -d '{"productId":1,"quantity":5}'

# 4. Check quantity after order
curl http://localhost:8080/api/products/1
# {"id":1,"quantity":25}  ✓ Reduced by 5

# 5. Cancel order
curl -X PUT http://localhost:8080/api/orders/1/cancel

# 6. Check quantity after cancellation
curl http://localhost:8080/api/products/1
# {"id":1,"quantity":30}  ✓ Restored to 30
```

**✅ Verification:**
- [ ] Initial quantity: 30
- [ ] After order quantity: 25
- [ ] After cancel quantity: 30
- [ ] Order status: CANCELLED

---

## Test 4: Analytics

### C++ Expected Output
```
Total Inventory Value: $6754.78
Total Product Count: 109 items
Products by Category:
  Electronics: 85 items
  Furniture: 37 items
```

### Java Spring Boot Test

**JUnit Test:**
```java
@Test
void testAnalytics() {
    // Create products (same as C++ test)
    inventoryService.addProduct("Laptop", "Electronics", 999.99, 10);
    inventoryService.addProduct("Mouse", "Electronics", 29.99, 50);
    inventoryService.addProduct("Keyboard", "Electronics", 79.99, 30);
    inventoryService.addProduct("Desk Chair", "Furniture", 199.99, 15);
    inventoryService.addProduct("Desk Lamp", "Furniture", 49.99, 25);
    
    // Create orders (same as C++ test)
    Order order1 = inventoryService.createOrder("John Doe");
    inventoryService.addItemToOrder(order1.getId(), 1L, 2);  // 2 Laptops
    inventoryService.addItemToOrder(order1.getId(), 2L, 3);  // 3 Mice
    
    Order order2 = inventoryService.createOrder("Jane Smith");
    inventoryService.addItemToOrder(order2.getId(), 4L, 1);  // 1 Chair
    inventoryService.addItemToOrder(order2.getId(), 5L, 2);  // 2 Lamps
    
    // Calculate analytics
    double totalValue = inventoryService.getTotalInventoryValue();
    int totalCount = inventoryService.getTotalProductCount();
    Map<String, Integer> categoryCount = inventoryService.getProductCountByCategory();
    
    // Verify
    assertEquals(6754.78, totalValue, 0.01);
    assertEquals(109, totalCount);
    assertEquals(85, categoryCount.get("Electronics"));
    assertEquals(37, categoryCount.get("Furniture"));
}
```

**REST API Test:**
```bash
# After setting up products and orders as above...

# Get total inventory value
curl http://localhost:8080/api/analytics/inventory-value
# Expected: {"totalValue": 6754.78}

# Get product count
curl http://localhost:8080/api/analytics/product-count
# Expected: {"totalCount": 109}

# Get category breakdown
curl http://localhost:8080/api/analytics/by-category
# Expected:
{
  "Electronics": 85,
  "Furniture": 37
}
```

**✅ Verification:**
- [ ] Total value matches: 6754.78
- [ ] Total count matches: 109
- [ ] Electronics count: 85
- [ ] Furniture count: 37

---

## Test 5: Utility Functions

### C++ Expected Output
```
Trimmed "  Hello World  " → "Hello World"
Uppercase "Hello World" → "HELLO WORLD"
Discount $100.00 at 20% → $80.00
Tax $100.00 at 8% → $8.00
```

### Java Spring Boot Test

**JUnit Test:**
```java
@Test
void testUtilityFunctions() {
    // String operations
    assertEquals("Hello World", Utils.trim("  Hello World  "));
    assertEquals("HELLO WORLD", Utils.toUpperCase("Hello World"));
    assertEquals("hello world", Utils.toLowerCase("Hello World"));
    
    // Math operations
    assertEquals(80.00, Utils.calculateDiscount(100.00, 20.0), 0.01);
    assertEquals(8.00, Utils.calculateTax(100.00, 8.0), 0.01);
    
    // Validation
    assertTrue(Utils.isValidProductName("AB"));
    assertFalse(Utils.isValidProductName("A"));
    assertFalse(Utils.isValidPrice(-10.0));
    assertFalse(Utils.isValidQuantity(-5));
    
    // Formatting
    assertEquals("$100.00", Utils.formatCurrency(100.00));
}
```

**✅ Verification:**
- [ ] String trim works correctly
- [ ] Case conversion works
- [ ] Discount calculation: $100 → $80
- [ ] Tax calculation: $8.00
- [ ] Validation logic matches

---

## Summary Checklist

### Core Functionality
- [ ] Products create with correct data
- [ ] Products retrieve by ID
- [ ] Products filter by category
- [ ] Orders create and calculate totals correctly
- [ ] Order items store product details
- [ ] Inventory deducts on order placement
- [ ] Inventory restores on order cancellation
- [ ] Order status transitions work

### Calculations (Must Match Exactly)
- [ ] Product total value = price × quantity
- [ ] Order subtotals calculated correctly
- [ ] Order totals sum all items
- [ ] Total inventory value matches
- [ ] Category counts match

### Business Logic
- [ ] Cannot order more than available stock
- [ ] Order completion changes status
- [ ] Order cancellation restores inventory
- [ ] Validation prevents invalid data

### JSON Responses
- [ ] All numeric values match (to 2 decimals)
- [ ] Field names match expected format
- [ ] Calculated fields present (inStock, totalValue, etc.)

---

## Common Issues and Solutions

### Issue: Decimal precision differences
**Solution:** Use `assertEquals(expected, actual, 0.01)` for floating-point comparisons

### Issue: Different ID generation
**Solution:** Compare relative relationships, not absolute IDs

### Issue: Timestamp differences
**Solution:** Don't compare exact timestamps; verify they exist and are recent

### Issue: Order of items in arrays
**Solution:** Sort before comparing or use contains() assertions

---

## Success Criteria

Your Java Spring Boot implementation is correct when:
1. ✅ All numeric calculations match C++ output
2. ✅ Inventory management behaves identically
3. ✅ All JUnit tests pass
4. ✅ All REST API calls return expected JSON
5. ✅ Edge cases (negative values, stock limits) handled correctly

**Total tests to pass: 15-20 test cases covering all features**

