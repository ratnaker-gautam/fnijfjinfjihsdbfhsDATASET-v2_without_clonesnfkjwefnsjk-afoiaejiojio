//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the Product structure
typedef struct Product {
    char name[50];
    int stock;
    float price;
} Product;

// Function to add a new product to the inventory
void addProduct(Product inventory[], int *size, char name[], int stock, float price) {
    if (*size >= 100) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(inventory[*size].name, name);
    inventory[*size].stock = stock;
    inventory[*size].price = price;
    (*size)++;
}

// Function to search for a product in the inventory
Product searchProduct(Product inventory[], int size, char name[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return inventory[i];
        }
    }

    Product notFound;
    notFound.stock = 0;
    notFound.price = 0.0;
    strcpy(notFound.name, "Not Found");
    return notFound;
}

// Function to update the stock of a product
void updateStock(Product inventory[], int *size, char name[], int newStock) {
    Product product = searchProduct(inventory, *size, name);

    if (product.stock == 0) {
        printf("Error: Product not found.\n");
        return;
    }

    product.stock = newStock;
}

// Function to display the entire inventory
void displayInventory(Product inventory[], int size) {
    printf("\nProduct Inventory\n");
    printf("------------------\n");

    for (int i = 0; i < size; i++) {
        printf("%s: %d units, $%.2f\n", inventory[i].name, inventory[i].stock, inventory[i].price);
    }
}

// Initialize the inventory array and size
Product inventory[100];
int inventorySize = 0;

// Main function
int main() {
    // Add some initial products to the inventory
    addProduct(inventory, &inventorySize, "Laptop", 10, 599.99);
    addProduct(inventory, &inventorySize, "Monitor", 5, 299.99);
    addProduct(inventory, &inventorySize, "Keyboard", 20, 19.99);

    // Search for a product
    Product searchedProduct = searchProduct(inventory, inventorySize, "Monitor");
    if (searchedProduct.stock != 0) {
        printf("Found product: %s, Stock: %d, Price: $%.2f\n", searchedProduct.name, searchedProduct.stock, searchedProduct.price);
    } else {
        printf("Product not found.\n");
    }

    // Update the stock of a product
    updateStock(inventory, &inventorySize, "Keyboard", 15);

    // Display the entire inventory
    displayInventory(inventory, inventorySize);

    return 0;
}