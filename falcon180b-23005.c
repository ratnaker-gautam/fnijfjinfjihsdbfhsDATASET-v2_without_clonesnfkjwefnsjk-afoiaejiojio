//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of products that can be stored in the warehouse
#define MAX_PRODUCTS 1000

// Define the structure for a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Initialize the warehouse with empty products
Product warehouse[MAX_PRODUCTS] = {{"", 0, 0}};

// Function to add a product to the warehouse
void addProduct(Product* product) {
    // Check if there is space in the warehouse
    if (warehouse[MAX_PRODUCTS - 1].name[0]!= '\0') {
        printf("Warehouse is full.\n");
        return;
    }

    // Add the product to the end of the warehouse
    strcpy(warehouse[MAX_PRODUCTS - 1].name, product->name);
    warehouse[MAX_PRODUCTS - 1].quantity = product->quantity;
    warehouse[MAX_PRODUCTS - 1].price = product->price;
}

// Function to remove a product from the warehouse
void removeProduct(char* name) {
    // Search for the product in the warehouse
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            // Remove the product from the warehouse
            warehouse[i].name[0] = '\0';
            warehouse[i].quantity = 0;
            warehouse[i].price = 0;
            printf("Product removed from the warehouse.\n");
            return;
        }
    }

    // Product not found in the warehouse
    printf("Product not found in the warehouse.\n");
}

// Function to update the quantity of a product in the warehouse
void updateQuantity(char* name, int quantity) {
    // Search for the product in the warehouse
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            // Update the quantity of the product
            warehouse[i].quantity = quantity;
            printf("Quantity of product updated.\n");
            return;
        }
    }

    // Product not found in the warehouse
    printf("Product not found in the warehouse.\n");
}

// Function to display the contents of the warehouse
void displayWarehouse() {
    printf("Warehouse Contents:\n");
    printf("--------------------\n");
    int i;
    for (i = 0; i < MAX_PRODUCTS; i++) {
        if (warehouse[i].name[0]!= '\0') {
            printf("Product Name: %s\n", warehouse[i].name);
            printf("Quantity: %d\n", warehouse[i].quantity);
            printf("Price: $%.2f\n", warehouse[i].price);
            printf("\n");
        }
    }
}

int main() {
    // Initialize a product
    Product product = {"Laptop", 10, 1000};

    // Add the product to the warehouse
    addProduct(&product);

    // Display the contents of the warehouse
    displayWarehouse();

    // Remove the product from the warehouse
    removeProduct("Laptop");

    // Display the contents of the warehouse
    displayWarehouse();

    // Update the quantity of a product in the warehouse
    updateQuantity("Laptop", 5);

    // Display the contents of the warehouse
    displayWarehouse();

    return 0;
}