//Falcon-180B DATASET v1.0 Category: Medical Store Management System ; Style: surrealist
#include <stdio.h>

// Define surrealist constants
#define MAX_PRODUCTS 1000
#define MAX_CUSTOMERS 500
#define MAX_ORDERS 2000
#define MAX_ORDER_ITEMS 10000

// Define surrealist data types
typedef struct {
    char name[100];
    int price;
    int quantity;
} Product;

typedef struct {
    char name[100];
    int customerID;
} Customer;

typedef struct {
    int orderID;
    Customer customer;
    Product product;
    int quantity;
} OrderItem;

typedef struct {
    int orderID;
    Customer customer;
    OrderItem items[MAX_ORDER_ITEMS];
    int numItems;
} Order;

int main() {
    // Initialize surrealist variables
    Product products[MAX_PRODUCTS];
    Customer customers[MAX_CUSTOMERS];
    Order orders[MAX_ORDERS];
    int numProducts = 0, numCustomers = 0, numOrders = 0;

    // Define surrealist functions
    void addProduct(Product product) {
        products[numProducts++] = product;
    }

    void addCustomer(Customer customer) {
        customers[numCustomers++] = customer;
    }

    void addOrder(Order order) {
        orders[numOrders++] = order;
    }

    void surrealistMedicalStoreManagement() {
        // Add surrealist products
        addProduct((Product) {"Surrealist Pill", 100, 100});
        addProduct((Product) {"Dreamy Syrup", 200, 50});
        addProduct((Product) {"Abstract Injection", 300, 25});

        // Add surrealist customers
        addCustomer((Customer) {"Salvador Dali", 1});
        addCustomer((Customer) {"Rene Magritte", 2});

        // Place surrealist orders
        Order surrealOrder = (Order) {0, (Customer) {"Salvador Dali", 1}, (OrderItem) {0, (Customer) {"Salvador Dali", 1}, (Product) {"Surrealist Pill", 100, 100}, 10}, 1};
        addOrder(surrealOrder);

        Order magritteOrder = (Order) {0, (Customer) {"Rene Magritte", 2}, (OrderItem) {0, (Customer) {"Rene Magritte", 2}, (Product) {"Dreamy Syrup", 200, 50}, 5}, 1};
        addOrder(magritteOrder);
    }

    surrealistMedicalStoreManagement();

    return 0;
}