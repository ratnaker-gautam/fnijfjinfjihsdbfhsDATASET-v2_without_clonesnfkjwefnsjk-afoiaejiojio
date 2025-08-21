//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_PRODUCT_NAME_LENGTH 50
#define MAX_PRODUCT_QUANTITY 100

// Define the structure of a product
typedef struct {
    char name[MAX_PRODUCT_NAME_LENGTH];
    int quantity;
} Product;

// Define the structure of a warehouse
typedef struct {
    Product products[MAX_WAREHOUSE_SIZE];
    int num_products;
} Warehouse;

// Function to initialize a warehouse
void init_warehouse(Warehouse* warehouse) {
    warehouse->num_products = 0;
}

// Function to add a product to the warehouse
void add_product(Warehouse* warehouse, char* name, int quantity) {
    if (warehouse->num_products >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full. Cannot add product.\n");
        return;
    }

    Product product;
    strcpy(product.name, name);
    product.quantity = quantity;

    warehouse->products[warehouse->num_products++] = product;
}

// Function to remove a product from the warehouse
void remove_product(Warehouse* warehouse, char* name) {
    int i;

    for (i = 0; i < warehouse->num_products; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->num_products--;

            for (int j = i; j < warehouse->num_products; j++) {
                warehouse->products[j] = warehouse->products[j+1];
            }

            printf("Product removed successfully.\n");
            return;
        }
    }

    printf("Product not found.\n");
}

// Function to display the contents of the warehouse
void display_warehouse(Warehouse* warehouse) {
    printf("Warehouse Contents:\n");

    for (int i = 0; i < warehouse->num_products; i++) {
        printf("Product Name: %s\n", warehouse->products[i].name);
        printf("Quantity: %d\n\n", warehouse->products[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_product(&warehouse, "Apples", 50);
    add_product(&warehouse, "Oranges", 25);
    add_product(&warehouse, "Bananas", 75);

    display_warehouse(&warehouse);

    remove_product(&warehouse, "Apples");

    display_warehouse(&warehouse);

    return 0;
}