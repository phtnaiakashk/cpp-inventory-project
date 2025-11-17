# C++ to Java Spring Boot Translation Guide

This document provides a detailed guide for translating the C++ Inventory Management System to Java Spring Boot.

## Project Structure Comparison

### C++ Project Structure
```
cpp_inventory_project/
├── include/
│   ├── Product.h
│   ├── Order.h
│   ├── InventoryService.h
│   └── Utils.h
└── src/
    ├── Product.cpp
    ├── Order.cpp
    ├── InventoryService.cpp
    ├── Utils.cpp
    └── main.cpp
```

### Java Spring Boot Structure
```
inventory-spring-boot/
├── pom.xml
└── src/main/java/com/inventory/
    ├── InventoryApplication.java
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
    └── dto/
        ├── CreateOrderRequest.java
        └── AddItemRequest.java
```

## File-by-File Translation

### 1. Product.h/cpp → Product.java

**C++ (Product.h)**
```cpp
class Product {
private:
    int id;
    std::string name;
    double price;
    int quantity;
public:
    Product(int id, const std::string& name, double price, int quantity);
    int getId() const;
    void setId(int id);
    // ... more methods
};
```

**Java (Product.java)**
```java
@Entity
@Table(name = "products")
public class Product {
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private Long id;
    
    @Column(nullable = false)
    private String name;
    
    @Column(nullable = false)
    private String category;
    
    @Column(nullable = false)
    private Double price;
    
    @Column(nullable = false)
    private Integer quantity;
    
    // Constructors
    public Product() {}
    
    public Product(String name, String category, Double price, Integer quantity) {
        this.name = name;
        this.category = category;
        this.price = price;
        this.quantity = quantity;
    }
    
    // Getters and Setters
    public Long getId() { return id; }
    public void setId(Long id) { this.id = id; }
    
    // Business methods
    public boolean isInStock() {
        return quantity > 0;
    }
    
    public Double getTotalValue() {
        return price * quantity;
    }
    
    public void updateQuantity(Integer change) {
        this.quantity += change;
        if (this.quantity < 0) {
            this.quantity = 0;
        }
    }
}
```

### 2. Order.h/cpp → Order.java + OrderItem.java

**C++ (Order.h)**
```cpp
class OrderItem {
public:
    int productId;
    std::string productName;
    int quantity;
    double unitPrice;
};

class Order {
private:
    int id;
    std::string customerName;
    std::vector<OrderItem> items;
    std::string status;
};
```

**Java (OrderItem.java)**
```java
@Embeddable
public class OrderItem {
    private Long productId;
    private String productName;
    private Integer quantity;
    private Double unitPrice;
    
    // Constructors, getters, setters
    public Double getSubtotal() {
        return quantity * unitPrice;
    }
}
```

**Java (Order.java)**
```java
@Entity
@Table(name = "orders")
public class Order {
    @Id
    @GeneratedValue(strategy = GenerationType.IDENTITY)
    private Long id;
    
    @Column(nullable = false)
    private String customerName;
    
    @ElementCollection
    @CollectionTable(name = "order_items", joinColumns = @JoinColumn(name = "order_id"))
    private List<OrderItem> items = new ArrayList<>();
    
    @Column(nullable = false)
    private String status = "PENDING";
    
    @Column(nullable = false)
    private LocalDateTime orderDate;
    
    @PrePersist
    protected void onCreate() {
        orderDate = LocalDateTime.now();
    }
    
    // Business methods
    public void addItem(OrderItem item) {
        items.add(item);
    }
    
    public Double calculateTotal() {
        return items.stream()
            .mapToDouble(OrderItem::getSubtotal)
            .sum();
    }
    
    public Integer getTotalItems() {
        return items.stream()
            .mapToInt(OrderItem::getQuantity)
            .sum();
    }
}
```

### 3. InventoryService.h/cpp → InventoryService.java

**C++ (InventoryService.h)**
```cpp
class InventoryService {
private:
    std::map<int, Product> products;
    std::map<int, Order> orders;
public:
    Product* addProduct(const std::string& name, ...);
    Product* getProduct(int id);
    std::vector<Product> getAllProducts();
};
```

**Java (InventoryService.java)**
```java
@Service
@Transactional
public class InventoryService {
    @Autowired
    private ProductRepository productRepository;
    
    @Autowired
    private OrderRepository orderRepository;
    
    public Product addProduct(String name, String category, Double price, Integer quantity) {
        Product product = new Product(name, category, price, quantity);
        return productRepository.save(product);
    }
    
    public Optional<Product> getProduct(Long id) {
        return productRepository.findById(id);
    }
    
    public List<Product> getAllProducts() {
        return productRepository.findAll();
    }
    
    public List<Product> getProductsByCategory(String category) {
        return productRepository.findByCategory(category);
    }
    
    public Order createOrder(String customerName) {
        Order order = new Order();
        order.setCustomerName(customerName);
        return orderRepository.save(order);
    }
    
    public boolean addItemToOrder(Long orderId, Long productId, Integer quantity) {
        Optional<Order> orderOpt = orderRepository.findById(orderId);
        Optional<Product> productOpt = productRepository.findById(productId);
        
        if (!orderOpt.isPresent() || !productOpt.isPresent()) {
            return false;
        }
        
        Order order = orderOpt.get();
        Product product = productOpt.get();
        
        if (product.getQuantity() < quantity) {
            throw new InsufficientStockException("Not enough stock for " + product.getName());
        }
        
        OrderItem item = new OrderItem(
            product.getId(),
            product.getName(),
            quantity,
            product.getPrice()
        );
        order.addItem(item);
        product.updateQuantity(-quantity);
        
        productRepository.save(product);
        orderRepository.save(order);
        
        return true;
    }
    
    public Double getTotalInventoryValue() {
        return productRepository.findAll().stream()
            .mapToDouble(Product::getTotalValue)
            .sum();
    }
}
```

### 4. Utils.h/cpp → Utils.java

**C++ (Utils.h)**
```cpp
class Utils {
public:
    static std::string toUpperCase(const std::string& str);
    static std::string formatCurrency(double amount);
    static bool isValidPrice(double price);
};
```

**Java (Utils.java)**
```java
@Component
public class Utils {
    public static String toUpperCase(String str) {
        return str != null ? str.toUpperCase() : "";
    }
    
    public static String toLowerCase(String str) {
        return str != null ? str.toLowerCase() : "";
    }
    
    public static String trim(String str) {
        return str != null ? str.trim() : "";
    }
    
    public static boolean isValidPrice(Double price) {
        return price != null && price >= 0.0;
    }
    
    public static boolean isValidQuantity(Integer quantity) {
        return quantity != null && quantity >= 0;
    }
    
    public static boolean isValidProductName(String name) {
        return name != null && name.length() >= 2 && name.length() <= 100;
    }
    
    public static String formatCurrency(Double amount) {
        return String.format("$%.2f", amount);
    }
    
    public static String getCurrentTimestamp() {
        return LocalDateTime.now().format(
            DateTimeFormatter.ofPattern("yyyy-MM-dd HH:mm:ss")
        );
    }
    
    public static Double calculateDiscount(Double price, Double percentage) {
        if (percentage < 0.0 || percentage > 100.0) {
            return price;
        }
        return price * (1.0 - percentage / 100.0);
    }
    
    public static Double calculateTax(Double amount, Double taxRate) {
        return amount * (taxRate / 100.0);
    }
}
```

### 5. main.cpp → InventoryController.java + Test Cases

**C++ (main.cpp)**
```cpp
int main() {
    InventoryService service;
    service.addProduct("Laptop", "Electronics", 999.99, 10);
    // ... more operations
}
```

**Java (InventoryController.java)**
```java
@RestController
@RequestMapping("/api")
public class InventoryController {
    @Autowired
    private InventoryService inventoryService;
    
    @GetMapping("/products")
    public ResponseEntity<List<Product>> getAllProducts() {
        return ResponseEntity.ok(inventoryService.getAllProducts());
    }
    
    @GetMapping("/products/{id}")
    public ResponseEntity<Product> getProduct(@PathVariable Long id) {
        return inventoryService.getProduct(id)
            .map(ResponseEntity::ok)
            .orElse(ResponseEntity.notFound().build());
    }
    
    @PostMapping("/products")
    public ResponseEntity<Product> addProduct(@RequestBody Product product) {
        Product saved = inventoryService.addProduct(
            product.getName(),
            product.getCategory(),
            product.getPrice(),
            product.getQuantity()
        );
        return ResponseEntity.status(HttpStatus.CREATED).body(saved);
    }
    
    @GetMapping("/products/category/{category}")
    public ResponseEntity<List<Product>> getProductsByCategory(
            @PathVariable String category) {
        return ResponseEntity.ok(
            inventoryService.getProductsByCategory(category)
        );
    }
    
    @PostMapping("/orders")
    public ResponseEntity<Order> createOrder(
            @RequestBody CreateOrderRequest request) {
        Order order = inventoryService.createOrder(request.getCustomerName());
        return ResponseEntity.status(HttpStatus.CREATED).body(order);
    }
    
    @PostMapping("/orders/{orderId}/items")
    public ResponseEntity<?> addItemToOrder(
            @PathVariable Long orderId,
            @RequestBody AddItemRequest request) {
        boolean success = inventoryService.addItemToOrder(
            orderId,
            request.getProductId(),
            request.getQuantity()
        );
        return success ? ResponseEntity.ok().build() 
                       : ResponseEntity.badRequest().build();
    }
    
    @GetMapping("/analytics/inventory-value")
    public ResponseEntity<Map<String, Double>> getTotalInventoryValue() {
        Double total = inventoryService.getTotalInventoryValue();
        return ResponseEntity.ok(Map.of("totalValue", total));
    }
}
```

## Testing Strategy

### C++ Testing (Console Output)
Run the C++ application and capture output:
```bash
./inventory_app > cpp_output.txt
```

### Java Spring Boot Testing

#### 1. JUnit Tests
```java
@SpringBootTest
class InventoryServiceTest {
    @Autowired
    private InventoryService service;
    
    @Test
    void testAddProduct() {
        Product product = service.addProduct("Laptop", "Electronics", 999.99, 10);
        assertNotNull(product.getId());
        assertEquals("Laptop", product.getName());
        assertEquals(999.99, product.getPrice());
    }
    
    @Test
    void testCreateOrder() {
        Product product = service.addProduct("Mouse", "Electronics", 29.99, 50);
        Order order = service.createOrder("John Doe");
        
        boolean success = service.addItemToOrder(
            order.getId(),
            product.getId(),
            2
        );
        
        assertTrue(success);
        assertEquals(59.98, order.calculateTotal());
    }
}
```

#### 2. REST API Testing (Postman/cURL)
```bash
# Add product
curl -X POST http://localhost:8080/api/products \
  -H "Content-Type: application/json" \
  -d '{"name":"Laptop","category":"Electronics","price":999.99,"quantity":10}'

# Get all products
curl http://localhost:8080/api/products

# Create order
curl -X POST http://localhost:8080/api/orders \
  -H "Content-Type: application/json" \
  -d '{"customerName":"John Doe"}'

# Add item to order
curl -X POST http://localhost:8080/api/orders/1/items \
  -H "Content-Type: application/json" \
  -d '{"productId":1,"quantity":2}'
```

## Comparison Checklist

Use this checklist to verify the translation:

- [ ] **Product Creation**: Both systems create products with same data
- [ ] **Product Retrieval**: Getting product by ID returns same values
- [ ] **Total Value Calculation**: Product total value matches (price × quantity)
- [ ] **Order Creation**: Orders created with correct customer names
- [ ] **Order Total**: Order totals match between C++ and Java
- [ ] **Inventory Deduction**: Quantity reduces when order is placed
- [ ] **Inventory Restoration**: Quantity restores when order is cancelled
- [ ] **Category Filtering**: Same products returned for category queries
- [ ] **Validation**: Both systems reject invalid inputs (negative prices, etc.)
- [ ] **Utility Functions**: String operations and calculations match

## Expected Results Table

| Operation | C++ Output | Java Spring Boot Output |
|-----------|------------|------------------------|
| Add Laptop (price: 999.99, qty: 10) | Total Value: $9999.90 | `{"totalValue": 9999.90}` |
| Order 2 Laptops | Total: $1999.98, Remaining: 8 | `{"total": 1999.98, "items": 2}` |
| Cancel Order | Laptop qty restored to 10 | Laptop quantity: 10 |
| Total Inventory Value | $9999.90 | `{"totalValue": 9999.90}` |

## Common Translation Pitfalls

1. **Memory Management**: C++ requires manual memory management; Java has garbage collection
2. **Null Safety**: C++ pointers can be null; use Optional in Java
3. **Collections**: C++ `std::vector` → Java `List<T>`, C++ `std::map` → Java `Map<K,V>`
4. **Strings**: C++ `std::string` → Java `String` (immutable)
5. **Data Types**: C++ `int` → Java `Integer`/`Long`, C++ `double` → Java `Double`
6. **Date/Time**: C++ `std::time_t` → Java `LocalDateTime`
7. **JSON Serialization**: C++ manual string building → Java Jackson automatic

## Additional Resources

- [Spring Boot Documentation](https://spring.io/projects/spring-boot)
- [Spring Data JPA](https://spring.io/projects/spring-data-jpa)
- [Jackson JSON](https://github.com/FasterXML/jackson)

