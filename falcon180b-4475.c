//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[MAX_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    int id;
    char name[MAX_SIZE];
} Customer;

typedef struct {
    int id;
    char name[MAX_SIZE];
    int quantity;
    float price;
} Order;

typedef struct {
    Product products[MAX_SIZE];
    int num_products;

    Customer customers[MAX_SIZE];
    int num_customers;

    Order orders[MAX_SIZE];
    int num_orders;
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
    warehouse->num_products = 0;
    warehouse->num_customers = 0;
    warehouse->num_orders = 0;
}

int add_product(Warehouse *warehouse, Product product) {
    if (warehouse->num_products >= MAX_SIZE) {
        return -1;
    }

    warehouse->products[warehouse->num_products++] = product;
    return 0;
}

int add_customer(Warehouse *warehouse, Customer customer) {
    if (warehouse->num_customers >= MAX_SIZE) {
        return -1;
    }

    warehouse->customers[warehouse->num_customers++] = customer;
    return 0;
}

int add_order(Warehouse *warehouse, Order order) {
    if (warehouse->num_orders >= MAX_SIZE) {
        return -1;
    }

    warehouse->orders[warehouse->num_orders++] = order;
    return 0;
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    Product product1 = {1, "Product 1", 10, 5.0};
    Product product2 = {2, "Product 2", 20, 10.0};

    add_product(&warehouse, product1);
    add_product(&warehouse, product2);

    Customer customer1 = {1, "Customer 1"};
    Customer customer2 = {2, "Customer 2"};

    add_customer(&warehouse, customer1);
    add_customer(&warehouse, customer2);

    Order order1 = {1, 1, 5, 25.0};
    Order order2 = {2, 2, 10, 100.0};

    add_order(&warehouse, order1);
    add_order(&warehouse, order2);

    printf("Number of products: %d\n", warehouse.num_products);
    printf("Number of customers: %d\n", warehouse.num_customers);
    printf("Number of orders: %d\n", warehouse.num_orders);

    return 0;
}