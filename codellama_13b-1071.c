//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: medieval
// Example C Program: Medieval Warehouse Management System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a product
struct Product {
    char name[100];
    int quantity;
    float price;
};

// Structure to represent a warehouse
struct Warehouse {
    struct Product products[100];
    int capacity;
};

// Function to add a product to the warehouse
void addProduct(struct Warehouse *warehouse, struct Product product) {
    // Check if the warehouse is full
    if (warehouse->capacity == 100) {
        printf("Warehouse is full, cannot add more products.\n");
        return;
    }

    // Add the product to the warehouse
    warehouse->products[warehouse->capacity] = product;
    warehouse->capacity++;
}

// Function to remove a product from the warehouse
void removeProduct(struct Warehouse *warehouse, char *name) {
    // Check if the warehouse is empty
    if (warehouse->capacity == 0) {
        printf("Warehouse is empty, cannot remove any products.\n");
        return;
    }

    // Find the product to remove
    int i;
    for (i = 0; i < warehouse->capacity; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            break;
        }
    }

    // Remove the product from the warehouse
    for (int j = i; j < warehouse->capacity - 1; j++) {
        warehouse->products[j] = warehouse->products[j + 1];
    }
    warehouse->capacity--;
}

// Function to list all products in the warehouse
void listProducts(struct Warehouse *warehouse) {
    // Check if the warehouse is empty
    if (warehouse->capacity == 0) {
        printf("Warehouse is empty, no products to list.\n");
        return;
    }

    // Print all products in the warehouse
    for (int i = 0; i < warehouse->capacity; i++) {
        printf("Product: %s\n", warehouse->products[i].name);
        printf("Quantity: %d\n", warehouse->products[i].quantity);
        printf("Price: %.2f\n", warehouse->products[i].price);
    }
}

int main() {
    // Create a warehouse with capacity for 100 products
    struct Warehouse warehouse = {0};
    warehouse.capacity = 100;

    // Add some products to the warehouse
    struct Product product1 = {"Sword", 10, 50.0};
    struct Product product2 = {"Shield", 20, 30.0};
    struct Product product3 = {"Armor", 30, 20.0};
    addProduct(&warehouse, product1);
    addProduct(&warehouse, product2);
    addProduct(&warehouse, product3);

    // Remove a product from the warehouse
    removeProduct(&warehouse, "Shield");

    // List all products in the warehouse
    listProducts(&warehouse);

    return 0;
}