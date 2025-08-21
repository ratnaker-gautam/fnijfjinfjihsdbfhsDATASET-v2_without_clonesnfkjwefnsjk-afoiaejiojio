//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

// Declare the product array
Product products[100];

// Initialize the product array
void initProducts() {
    for (int i = 0; i < 100; i++) {
        products[i].id = 0;
        strcpy(products[i].name, "");
        products[i].quantity = 0;
        products[i].price = 0.0;
    }
}

// Add a product to the array
void addProduct(Product product) {
    for (int i = 0; i < 100; i++) {
        if (products[i].id == 0) {
            products[i] = product;
            break;
        }
    }
}

// Remove a product from the array
void removeProduct(int id) {
    for (int i = 0; i < 100; i++) {
        if (products[i].id == id) {
            products[i].id = 0;
            strcpy(products[i].name, "");
            products[i].quantity = 0;
            products[i].price = 0.0;
            break;
        }
    }
}

// Update a product in the array
void updateProduct(Product product) {
    for (int i = 0; i < 100; i++) {
        if (products[i].id == product.id) {
            products[i] = product;
            break;
        }
    }
}

// Print the product array
void printProducts() {
    printf("ID\tName\t\t\tQuantity\tPrice\n");
    for (int i = 0; i < 100; i++) {
        if (products[i].id != 0) {
            printf("%d\t%-20s\t%d\t\t%.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
        }
    }
}

// Main function
int main() {
    // Initialize the product array
    initProducts();

    // Add some products to the array
    Product product1 = {1, "iPhone 14 Pro", 10, 999.99};
    Product product2 = {2, "Samsung Galaxy S23 Ultra", 15, 1199.99};
    Product product3 = {3, "Google Pixel 7 Pro", 12, 899.99};
    addProduct(product1);
    addProduct(product2);
    addProduct(product3);

    // Print the product array
    printf("Initial Product Inventory:\n");
    printProducts();

    // Update the quantity of the first product
    product1.quantity = 15;
    updateProduct(product1);

    // Remove the second product
    removeProduct(2);

    // Print the updated product array
    printf("\nUpdated Product Inventory:\n");
    printProducts();

    return 0;
}