//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of products and warehouses
#define MAX_PRODUCTS 100
#define MAX_WAREHOUSES 10

// Define the structure for a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define the structure for a warehouse
typedef struct {
    char location[50];
    Product products[MAX_PRODUCTS];
} Warehouse;

// Function to initialize a warehouse with default values
void initWarehouse(Warehouse *warehouse) {
    strcpy(warehouse->location, "Default Warehouse");
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        warehouse->products[i].quantity = 0;
        warehouse->products[i].price = 0;
    }
}

// Function to add a product to a warehouse
void addProduct(Warehouse *warehouse, Product product) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse->products[i].quantity == 0) {
            strcpy(warehouse->products[i].name, product.name);
            warehouse->products[i].quantity = product.quantity;
            warehouse->products[i].price = product.price;
            return;
        }
    }
    printf("Warehouse is full.\n");
}

// Function to remove a product from a warehouse
void removeProduct(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            warehouse->products[i].quantity = 0;
            return;
        }
    }
    printf("Product not found.\n");
}

// Function to display the products in a warehouse
void displayWarehouse(Warehouse warehouse) {
    printf("Warehouse at %s:\n", warehouse.location);
    printf("---------------------\n");
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse.products[i].quantity > 0) {
            printf("%-20s %10d $%.2f\n", warehouse.products[i].name, warehouse.products[i].quantity, warehouse.products[i].price);
        }
    }
    printf("---------------------\n");
}

// Main function
int main() {
    Warehouse warehouse1;
    initWarehouse(&warehouse1);

    addProduct(&warehouse1, (Product) {"Apples", 100, 0.50});
    addProduct(&warehouse1, (Product) {"Oranges", 50, 0.75});

    displayWarehouse(warehouse1);

    removeProduct(&warehouse1, "Apples");

    displayWarehouse(warehouse1);

    return 0;
}