//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_QUANTITY 1000
#define MAX_WAREHOUSE_NAME_LENGTH 50
#define MAX_WAREHOUSE_CAPACITY 1000

// Define product structure
typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

// Define warehouse structure
typedef struct {
    char name[MAX_WAREHOUSE_NAME_LENGTH];
    int capacity;
    Product products[MAX_WAREHOUSE_CAPACITY];
} Warehouse;

// Function to add a product to a warehouse
void add_product(Warehouse *warehouse, Product product) {
    int i;
    for (i = 0; i < warehouse->capacity; i++) {
        if (warehouse->products[i].quantity == 0) {
            strcpy(warehouse->products[i].name, product.name);
            warehouse->products[i].quantity = product.quantity;
            return;
        }
    }
    printf("Warehouse is full. Cannot add product.\n");
}

// Function to remove a product from a warehouse
void remove_product(Warehouse *warehouse, char *product_name) {
    int i;
    for (i = 0; i < warehouse->capacity; i++) {
        if (strcmp(warehouse->products[i].name, product_name) == 0) {
            warehouse->products[i].quantity = 0;
            return;
        }
    }
    printf("Product not found in warehouse.\n");
}

// Function to display products in a warehouse
void display_warehouse_products(Warehouse warehouse) {
    int i;
    printf("Warehouse Products:\n");
    for (i = 0; i < warehouse.capacity; i++) {
        if (warehouse.products[i].quantity > 0) {
            printf("%s: %d\n", warehouse.products[i].name, warehouse.products[i].quantity);
        }
    }
}

// Main function
int main() {
    Warehouse warehouse1;
    strcpy(warehouse1.name, "Warehouse 1");
    warehouse1.capacity = 5;
    add_product(&warehouse1, (Product){"Product 1", 10});
    add_product(&warehouse1, (Product){"Product 2", 20});
    display_warehouse_products(warehouse1);
    remove_product(&warehouse1, "Product 1");
    display_warehouse_products(warehouse1);
    return 0;
}