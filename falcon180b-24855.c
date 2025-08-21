//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100

// Struct to represent a product
typedef struct {
    char name[50];
    int quantity;
} Product;

// Struct to represent a warehouse
typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Warehouse;

// Function to initialize a warehouse
void init_warehouse(Warehouse *warehouse) {
    warehouse->num_products = 0;
}

// Function to add a product to the warehouse
void add_product(Warehouse *warehouse, Product product) {
    if (warehouse->num_products >= MAX_PRODUCTS) {
        printf("Warehouse is full. Cannot add more products.\n");
        return;
    }
    warehouse->products[warehouse->num_products++] = product;
}

// Function to remove a product from the warehouse
void remove_product(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i] = warehouse->products[--warehouse->num_products];
            printf("Product removed from warehouse.\n");
            return;
        }
    }
    printf("Product not found in warehouse.\n");
}

// Function to display all products in the warehouse
void display_products(Warehouse *warehouse) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("Name: %s, Quantity: %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

// Main function
int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);
    add_product(&warehouse, (Product) {"Apple", 10});
    add_product(&warehouse, (Product) {"Orange", 20});
    display_products(&warehouse);
    remove_product(&warehouse, "Apple");
    display_products(&warehouse);
    return 0;
}