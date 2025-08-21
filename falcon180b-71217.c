//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_SIZE 20
#define MAX_CUSTOMER_SIZE 20

typedef struct {
    char name[MAX_PRODUCT_SIZE];
    int quantity;
    float price;
} Product;

typedef struct {
    char name[MAX_CUSTOMER_SIZE];
    int creditLimit;
} Customer;

typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    Customer customers[MAX_CUSTOMER_SIZE];
    int numProducts;
    int numCustomers;
} Warehouse;

void initializeWarehouse(Warehouse* w) {
    w->numProducts = 0;
    w->numCustomers = 0;
}

bool addProduct(Warehouse* w, Product p) {
    if (w->numProducts >= MAX_WAREHOUSE_SIZE) {
        return false;
    }
    w->products[w->numProducts++] = p;
    return true;
}

bool addCustomer(Warehouse* w, Customer c) {
    if (w->numCustomers >= MAX_CUSTOMER_SIZE) {
        return false;
    }
    w->customers[w->numCustomers++] = c;
    return true;
}

int main() {
    Warehouse w;
    initializeWarehouse(&w);

    Product p1 = {"Product 1", 100, 10.0};
    Product p2 = {"Product 2", 50, 20.0};
    Customer c1 = {"Customer 1", 1000};
    Customer c2 = {"Customer 2", 500};

    addProduct(&w, p1);
    addProduct(&w, p2);
    addCustomer(&w, c1);
    addCustomer(&w, c2);

    printf("Number of products: %d\n", w.numProducts);
    printf("Number of customers: %d\n", w.numCustomers);

    return 0;
}