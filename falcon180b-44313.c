//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of products and suppliers
#define MAX_PRODUCTS 100
#define MAX_SUPPLIERS 50

// Define the structure for a product
typedef struct {
    char name[50];
    int quantity;
    float price;
    int supplier_id;
} Product;

// Define the structure for a supplier
typedef struct {
    char name[50];
    int id;
} Supplier;

// Define the structure for an order
typedef struct {
    int order_id;
    Product product;
    int quantity;
    float total_price;
} Order;

// Initialize the product and supplier arrays
Product products[MAX_PRODUCTS];
Supplier suppliers[MAX_SUPPLIERS];

// Initialize the number of products and suppliers
int num_products = 0;
int num_suppliers = 0;

// Function to add a product
void add_product(char* name, int quantity, float price, int supplier_id) {
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;
    products[num_products].supplier_id = supplier_id;
    num_products++;
}

// Function to add a supplier
void add_supplier(char* name, int id) {
    strcpy(suppliers[num_suppliers].name, name);
    suppliers[num_suppliers].id = id;
    num_suppliers++;
}

// Function to place an order
void place_order(int order_id, int product_id, int quantity) {
    Order order;
    order.order_id = order_id;
    order.product = products[product_id];
    order.quantity = quantity;
    order.total_price = order.product.price * order.quantity;
    printf("Order placed successfully! Order ID: %d\n", order_id);
    printf("Product: %s\n", order.product.name);
    printf("Quantity: %d\n", order.quantity);
    printf("Total Price: $%.2f\n", order.total_price);
}

// Main function
int main() {
    // Add some products
    add_product("Apple", 100, 0.50, 1);
    add_product("Banana", 50, 0.25, 2);
    add_product("Orange", 200, 0.75, 1);

    // Add some suppliers
    add_supplier("Supplier A", 1);
    add_supplier("Supplier B", 2);

    // Place an order
    place_order(1, 0, 50);

    return 0;
}