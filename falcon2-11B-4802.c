//Falcon2-11B DATASET v1.0 Category: Product Inventory System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define a structure to hold product information
struct product {
    char name[50];
    int quantity;
};

// Define a function to print product information
void printProduct(struct product p) {
    printf("Name: %s\n", p.name);
    printf("Quantity: %d\n", p.quantity);
}

// Define a function to add a new product to the inventory
void addProduct(struct product* products, int numProducts, char* name, int quantity) {
    products[numProducts] = (struct product) {name, quantity};
    printf("Product added to inventory: %s (%d)\n", name, quantity);
}

// Define a function to update the quantity of a product in the inventory
void updateProduct(struct product* products, int numProducts, char* name, int quantity) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            printf("Quantity of product %s updated to %d\n", name, quantity);
            break;
        }
    }
}

// Define a function to remove a product from the inventory
void removeProduct(struct product* products, int numProducts, char* name) {
    for (int i = 0; i < numProducts; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < numProducts - 1; j++) {
                products[j] = products[j + 1];
            }
            numProducts--;
            printf("Product %s removed from inventory\n", name);
            break;
        }
    }
}

int main() {
    struct product products[100];
    int numProducts = 0;
    
    // Add some products to the inventory
    addProduct(products, numProducts, "Apples", 50);
    addProduct(products, numProducts, "Bananas", 75);
    addProduct(products, numProducts, "Oranges", 100);
    
    // Print the product information
    printf("Product Inventory:\n");
    for (int i = 0; i < numProducts; i++) {
        printProduct(products[i]);
    }
    
    // Update the quantity of a product
    updateProduct(products, numProducts, "Bananas", 80);
    
    // Remove a product from the inventory
    removeProduct(products, numProducts, "Apples");
    
    printf("\nUpdated Product Inventory:\n");
    for (int i = 0; i < numProducts; i++) {
        printProduct(products[i]);
    }
    
    return 0;
}