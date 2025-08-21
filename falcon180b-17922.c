//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_CAPACITY 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 1000

// Structure for a product in the warehouse
typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

// Structure for the warehouse
typedef struct {
    Product products[MAX_WAREHOUSE_CAPACITY];
    int num_products;
} Warehouse;

// Function to initialize the warehouse
void init_warehouse(Warehouse *warehouse) {
    warehouse->num_products = 0;
}

// Function to add a product to the warehouse
void add_product(Warehouse *warehouse, const char *name, int quantity) {
    if (warehouse->num_products >= MAX_WAREHOUSE_CAPACITY) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;

    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity += quantity;
            return;
        }
    }

    warehouse->products[warehouse->num_products] = product;
    warehouse->num_products++;
}

// Function to remove a product from the warehouse
void remove_product(Warehouse *warehouse, const char *name, int quantity) {
    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            if (warehouse->products[i].quantity >= quantity) {
                warehouse->products[i].quantity -= quantity;
            } else {
                printf("Error: Not enough quantity of product '%s'.\n", name);
            }
            return;
        }
    }

    printf("Error: Product '%s' not found in the warehouse.\n", name);
}

// Function to display the current state of the warehouse
void display_warehouse(Warehouse *warehouse) {
    printf("Current state of the warehouse:\n");
    printf("---------------------------------\n");

    int i;
    for (i = 0; i < warehouse->num_products; i++) {
        printf("%-50s %d\n", warehouse->products[i].name, warehouse->products[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, "Apples", 100);
    add_product(&warehouse, "Bananas", 200);
    add_product(&warehouse, "Oranges", 300);

    display_warehouse(&warehouse);

    remove_product(&warehouse, "Apples", 50);

    display_warehouse(&warehouse);

    return 0;
}