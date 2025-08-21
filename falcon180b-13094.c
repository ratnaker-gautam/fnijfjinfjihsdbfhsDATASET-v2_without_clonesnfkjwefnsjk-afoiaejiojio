//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_CATEGORIES 100
#define MAX_SUPPLIERS 100
#define MAX_ORDERS 1000
#define MAX_ORDER_LINES 1000

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
    int category_id;
    int supplier_id;
} Product;

typedef struct {
    int id;
    char name[50];
} Category;

typedef struct {
    int id;
    char name[50];
} Supplier;

typedef struct {
    int id;
    char name[50];
    int category_id;
    int supplier_id;
    float price;
    int quantity;
} Order;

typedef struct {
    int id;
    int product_id;
    int quantity;
    float price;
} OrderLine;

Product products[MAX_PRODUCTS];
Category categories[MAX_CATEGORIES];
Supplier suppliers[MAX_SUPPLIERS];
Order orders[MAX_ORDERS];
OrderLine orderLines[MAX_ORDER_LINES];

int num_products = 0;
int num_categories = 0;
int num_suppliers = 0;
int num_orders = 0;
int num_order_lines = 0;

void addProduct(Product* product) {
    products[num_products] = *product;
    num_products++;
}

void addCategory(Category* category) {
    categories[num_categories] = *category;
    num_categories++;
}

void addSupplier(Supplier* supplier) {
    suppliers[num_suppliers] = *supplier;
    num_suppliers++;
}

void addOrder(Order* order) {
    orders[num_orders] = *order;
    num_orders++;
}

void addOrderLine(OrderLine* orderLine) {
    orderLines[num_order_lines] = *orderLine;
    num_order_lines++;
}

int main() {
    // Add products
    Product product1 = {1, "Product 1", 100, 10.00, 1, 1};
    Product product2 = {2, "Product 2", 200, 20.00, 1, 1};
    addProduct(&product1);
    addProduct(&product2);

    // Add categories
    Category category1 = {1, "Category 1"};
    Category category2 = {2, "Category 2"};
    addCategory(&category1);
    addCategory(&category2);

    // Add suppliers
    Supplier supplier1 = {1, "Supplier 1"};
    Supplier supplier2 = {2, "Supplier 2"};
    addSupplier(&supplier1);
    addSupplier(&supplier2);

    // Add orders
    Order order1 = {1, "Order 1", 1, 1, 10.00, 100};
    Order order2 = {2, "Order 2", 2, 2, 20.00, 200};
    addOrder(&order1);
    addOrder(&order2);

    // Add order lines
    OrderLine orderLine1 = {1, 1, 50, 5.00};
    OrderLine orderLine2 = {2, 2, 100, 10.00};
    addOrderLine(&orderLine1);
    addOrderLine(&orderLine2);

    return 0;
}