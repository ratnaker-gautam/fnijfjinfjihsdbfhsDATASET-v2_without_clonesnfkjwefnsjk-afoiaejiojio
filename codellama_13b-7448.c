//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: single-threaded
/*
 * Product Inventory System Example Program
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 32

// Product structure
typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    double price;
} Product;

// Inventory structure
typedef struct {
    Product products[MAX_PRODUCTS];
    int count;
} Inventory;

// Function to print inventory
void printInventory(Inventory *inventory) {
    printf("Inventory:\n");
    for (int i = 0; i < inventory->count; i++) {
        printf("Product %d: %s (%d units, %.2f)\n", i, inventory->products[i].name, inventory->products[i].quantity, inventory->products[i].price);
    }
}

// Function to add product to inventory
void addProduct(Inventory *inventory, char *name, int quantity, double price) {
    if (inventory->count >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }

    strcpy(inventory->products[inventory->count].name, name);
    inventory->products[inventory->count].quantity = quantity;
    inventory->products[inventory->count].price = price;

    inventory->count++;
}

// Function to remove product from inventory
void removeProduct(Inventory *inventory, char *name) {
    for (int i = 0; i < inventory->count; i++) {
        if (strcmp(inventory->products[i].name, name) == 0) {
            // Remove product from inventory
            for (int j = i; j < inventory->count - 1; j++) {
                inventory->products[j] = inventory->products[j + 1];
            }
            inventory->count--;
            break;
        }
    }
}

int main() {
    // Create inventory
    Inventory inventory;
    inventory.count = 0;

    // Add products to inventory
    addProduct(&inventory, "Apple", 10, 0.5);
    addProduct(&inventory, "Banana", 20, 0.3);
    addProduct(&inventory, "Orange", 30, 0.4);

    // Print inventory
    printInventory(&inventory);

    // Remove product from inventory
    removeProduct(&inventory, "Apple");

    // Print inventory again
    printInventory(&inventory);

    return 0;
}