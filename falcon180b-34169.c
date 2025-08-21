//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a product
typedef struct {
    char* name;
    int quantity;
    float price;
} Product;

// Function to add a new product to the warehouse
void addProduct(Product* warehouse, int size, int capacity, char* name, int quantity, float price) {
    Product newProduct = {name, quantity, price};
    
    // Check if there is enough space in the warehouse
    if (size >= capacity) {
        printf("Sorry, the warehouse is full! ");
        return;
    }
    
    // Add the new product to the warehouse
    warehouse[size] = newProduct;
    size++;
}

// Function to remove a product from the warehouse
void removeProduct(Product* warehouse, int size, int capacity, char* name) {
    // Search for the product in the warehouse
    for (int i = 0; i < size; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            // Remove the product from the warehouse
            for (int j = i; j < size - 1; j++) {
                warehouse[j] = warehouse[j + 1];
            }
            size--;
            printf("Product removed successfully! ");
            return;
        }
    }
    
    printf("Product not found in the warehouse. ");
}

// Function to display the current state of the warehouse
void displayWarehouse(Product* warehouse, int size, int capacity) {
    printf("Current state of the warehouse:\n");
    printf("---------------------------------\n");
    printf("Size: %d\n", size);
    printf("Capacity: %d\n", capacity);
    printf("---------------------------------\n");
    
    if (size == 0) {
        printf("The warehouse is empty. ");
    } else {
        printf("Products in the warehouse:\n");
        for (int i = 0; i < size; i++) {
            printf("%s - Quantity: %d - Price: $%.2f\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
        }
    }
}

int main() {
    Product warehouse[100]; // Initialize the warehouse with a capacity of 100 products
    
    // Add some products to the warehouse
    addProduct(warehouse, 0, 100, "Apples", 50, 1.00);
    addProduct(warehouse, 1, 100, "Oranges", 25, 0.50);
    addProduct(warehouse, 2, 100, "Bananas", 75, 0.25);
    
    // Display the current state of the warehouse
    displayWarehouse(warehouse, 3, 100);
    
    // Remove a product from the warehouse
    removeProduct(warehouse, 3, 100, "Apples");
    
    // Display the current state of the warehouse after removing a product
    displayWarehouse(warehouse, 2, 100);
    
    return 0;
}