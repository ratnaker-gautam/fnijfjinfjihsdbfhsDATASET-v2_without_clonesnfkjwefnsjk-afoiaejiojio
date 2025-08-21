//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

// Struct for storing product details
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Struct for storing warehouse details
typedef struct {
    char name[50];
    int capacity;
    Product products[MAX_PRODUCTS];
} Warehouse;

// Function to add a product to the warehouse
void addProduct(Warehouse *warehouse, char *productName, int quantity, float price) {
    // Find an empty slot in the warehouse
    for (int i = 0; i < warehouse->capacity; i++) {
        if (warehouse->products[i].name[0] == '\0') {
            // Found an empty slot, add the product
            strcpy(warehouse->products[i].name, productName);
            warehouse->products[i].quantity = quantity;
            warehouse->products[i].price = price;
            return;
        }
    }

    // Warehouse is full
    printf("Warehouse is full, cannot add product.\n");
}

// Function to remove a product from the warehouse
void removeProduct(Warehouse *warehouse, char *productName) {
    // Find the product in the warehouse
    for (int i = 0; i < warehouse->capacity; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            // Found the product, remove it
            memset(&warehouse->products[i], 0, sizeof(Product));
            return;
        }
    }

    // Product not found
    printf("Product not found in warehouse.\n");
}

// Function to update the quantity of a product
void updateQuantity(Warehouse *warehouse, char *productName, int quantity) {
    // Find the product in the warehouse
    for (int i = 0; i < warehouse->capacity; i++) {
        if (strcmp(warehouse->products[i].name, productName) == 0) {
            // Found the product, update the quantity
            warehouse->products[i].quantity = quantity;
            return;
        }
    }

    // Product not found
    printf("Product not found in warehouse.\n");
}

// Function to print the warehouse inventory
void printInventory(Warehouse *warehouse) {
    printf("Warehouse inventory:\n");
    for (int i = 0; i < warehouse->capacity; i++) {
        if (warehouse->products[i].name[0] != '\0') {
            printf("%s - %d @ $%.2f\n", warehouse->products[i].name, warehouse->products[i].quantity, warehouse->products[i].price);
        }
    }
}

int main() {
    // Create a warehouse with 100 products
    Warehouse warehouse;
    strcpy(warehouse.name, "Acme Inc.");
    warehouse.capacity = 100;

    // Add some products to the warehouse
    addProduct(&warehouse, "Apple", 100, 1.99);
    addProduct(&warehouse, "Banana", 50, 0.99);
    addProduct(&warehouse, "Orange", 75, 2.49);

    // Remove a product from the warehouse
    removeProduct(&warehouse, "Banana");

    // Update the quantity of a product
    updateQuantity(&warehouse, "Apple", 200);

    // Print the warehouse inventory
    printInventory(&warehouse);

    return 0;
}