//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to represent a product in the warehouse
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define a structure to represent the warehouse
typedef struct {
    char name[50];
    int capacity;
    int numProducts;
    Product products[100];
} Warehouse;

// Function to add a product to the warehouse
void addProduct(Warehouse* warehouse, char* name, int quantity, float price) {
    // Check if the warehouse is full
    if (warehouse->numProducts >= warehouse->capacity) {
        printf("Warehouse is full.\n");
        return;
    }
    
    // Allocate memory for a new product
    Product newProduct;
    strcpy(newProduct.name, name);
    newProduct.quantity = quantity;
    newProduct.price = price;
    
    // Check if the new product is already in the warehouse
    for (int i = 0; i < warehouse->numProducts; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            printf("Product %s is already in the warehouse.\n", name);
            return;
        }
    }
    
    // Add the new product to the warehouse
    strcpy(warehouse->products[warehouse->numProducts].name, name);
    warehouse->products[warehouse->numProducts].quantity = quantity;
    warehouse->products[warehouse->numProducts].price = price;
    warehouse->numProducts++;
}

// Function to remove a product from the warehouse
void removeProduct(Warehouse* warehouse, char* name) {
    // Check if the product is in the warehouse
    for (int i = 0; i < warehouse->numProducts; i++) {
        if (strcmp(warehouse->products[i].name, name) == 0) {
            // Remove the product from the warehouse
            strcpy(warehouse->products[i].name, " ");
            warehouse->products[i].quantity = 0;
            warehouse->products[i].price = 0;
            warehouse->numProducts--;
            return;
        }
    }
    
    // Product not found
    printf("Product %s is not in the warehouse.\n", name);
}

// Function to print the contents of the warehouse
void printWarehouse(Warehouse* warehouse) {
    printf("Warehouse: %s\n", warehouse->name);
    printf("Capacity: %d\n", warehouse->capacity);
    printf("Number of products: %d\n", warehouse->numProducts);
    printf("Products:\n");
    
    for (int i = 0; i < warehouse->numProducts; i++) {
        printf("- %s: %d units @ $%.2f\n", warehouse->products[i].name,
               warehouse->products[i].quantity, warehouse->products[i].price);
    }
}

int main() {
    // Create a new warehouse
    Warehouse warehouse;
    strcpy(warehouse.name, "ABC Warehouse");
    warehouse.capacity = 100;
    
    // Add some products to the warehouse
    addProduct(&warehouse, "Widget A", 50, 10.99);
    addProduct(&warehouse, "Widget B", 30, 15.49);
    addProduct(&warehouse, "Widget C", 80, 12.99);
    addProduct(&warehouse, "Widget D", 10, 9.99);
    
    // Print the contents of the warehouse
    printWarehouse(&warehouse);
    
    // Remove a product from the warehouse
    removeProduct(&warehouse, "Widget C");
    
    // Print the contents of the warehouse again
    printWarehouse(&warehouse);
    
    return 0;
}