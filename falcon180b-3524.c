//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_CUSTOMERS 50
#define MAX_ORDERS 100
#define MAX_WAREHOUSE_SIZE 1000

typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

typedef struct {
    char name[50];
    int customer_id;
} Customer;

typedef struct {
    int order_id;
    int customer_id;
    int product_id;
    int quantity;
    float total_price;
} Order;

typedef struct {
    Product products[MAX_PRODUCTS];
    Customer customers[MAX_CUSTOMERS];
    Order orders[MAX_ORDERS];
    int num_products;
    int num_customers;
    int num_orders;
    int warehouse_size;
} Warehouse;

void initialize_warehouse(Warehouse *warehouse) {
    warehouse->num_products = 0;
    warehouse->num_customers = 0;
    warehouse->num_orders = 0;
    warehouse->warehouse_size = MAX_WAREHOUSE_SIZE;
}

int add_product(Warehouse *warehouse, Product product) {
    if (warehouse->num_products >= MAX_PRODUCTS) {
        return -1;
    }
    warehouse->products[warehouse->num_products++] = product;
    return 0;
}

int add_customer(Warehouse *warehouse, Customer customer) {
    if (warehouse->num_customers >= MAX_CUSTOMERS) {
        return -1;
    }
    warehouse->customers[warehouse->num_customers++] = customer;
    return 0;
}

int add_order(Warehouse *warehouse, Order order) {
    if (warehouse->num_orders >= MAX_ORDERS) {
        return -1;
    }
    warehouse->orders[warehouse->num_orders++] = order;
    return 0;
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    Product product1 = {"Product 1", 100, 10.0};
    add_product(&warehouse, product1);

    Customer customer1 = {"Customer 1", 1};
    add_customer(&warehouse, customer1);

    Order order1 = {1, 1, 1, 10, 100.0};
    add_order(&warehouse, order1);

    return 0;
}