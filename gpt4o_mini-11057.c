//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// A Product structure that embodies the romance of inventory
typedef struct {
    char name[50];
    int id;
    int quantity;
    float price;
} Product;

// A Warehouse structure as a lover cares for its treasures
typedef struct {
    Product products[100];
    int count;
} Warehouse;

// Function to initialize the Warehouse
void initWarehouse(Warehouse *warehouse) {
    warehouse->count = 0;
}

// Function to add a product to the Warehouse, a symbol of nurturing care
void addProduct(Warehouse *warehouse, char *name, int id, int quantity, float price) {
    if (warehouse->count < 100) {
        Product newProduct;
        strcpy(newProduct.name, name);
        newProduct.id = id;
        newProduct.quantity = quantity;
        newProduct.price = price;
        warehouse->products[warehouse->count++] = newProduct;
        printf("A new bond formed with %s has been added to the Warehouse.\n", name);
    } else {
        printf("The Warehouse can no longer hold any more items, it's full of memories.\n");
    }
}

// Function to remove a product from the Warehouse, a bittersweet farewell
void removeProduct(Warehouse *warehouse, int id) {
    for (int i = 0; i < warehouse->count; i++) {
        if (warehouse->products[i].id == id) {
            printf("Parting ways with %s, the memories will linger...\n", warehouse->products[i].name);
            for (int j = i; j < warehouse->count - 1; j++) {
                warehouse->products[j] = warehouse->products[j + 1];
            }
            warehouse->count--;
            return;
        }
    }
    printf("The heart yearns as we couldn't find the product with ID: %d.\n", id);
}

// A function to display all products, a voyage through cherished moments
void displayProducts(Warehouse *warehouse) {
    printf("\n--- Products in the Warehouse ---\n");
    for (int i = 0; i < warehouse->count; i++) {
        printf("ID: %d | Name: %s | Quantity: %d | Price: %.2f\n",
               warehouse->products[i].id,
               warehouse->products[i].name,
               warehouse->products[i].quantity,
               warehouse->products[i].price);
    }
    printf("---------------------------------\n");
}

// Function to search for a product, as one searches for love
void searchProduct(Warehouse *warehouse, int id) {
    for (int i = 0; i < warehouse->count; i++) {
        if (warehouse->products[i].id == id) {
            printf("Found the beloved %s, with quantity: %d and price: %.2f.\n",
                   warehouse->products[i].name,
                   warehouse->products[i].quantity,
                   warehouse->products[i].price);
            return;
        }
    }
    printf("Alas, the heart cannot find the product with ID: %d.\n", id);
}

// The main function where this romantic tale unfolds
int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    // Adding products, like adding memories to our love story
    addProduct(&warehouse, "Rose", 1, 10, 1.99);
    addProduct(&warehouse, "Chocolate", 2, 5, 3.49);
    addProduct(&warehouse, "Teddy Bear", 3, 15, 12.99);
    
    // Displaying all cherished products
    displayProducts(&warehouse);

    // Searching for a product
    searchProduct(&warehouse, 2);
    
    // Removing a product
    removeProduct(&warehouse, 1);
    
    // Displaying products after deletion as the heart continues to beat
    displayProducts(&warehouse);
    
    // Attempt to remove non-existent product
    removeProduct(&warehouse, 5);
    
    // Searching for a product that no longer exists
    searchProduct(&warehouse, 1);
    
    return 0;
}