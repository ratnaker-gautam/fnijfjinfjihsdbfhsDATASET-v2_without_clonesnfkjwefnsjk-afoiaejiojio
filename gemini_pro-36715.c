//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
typedef struct Product {
    int id;
    char name[50];
    int quantity;
    float price;
} Product;

// Array to store products
Product products[100];

// Number of products in the array
int num_products = 0;

// Function to add a product to the inventory
void add_product(Product product) {
    products[num_products] = product;
    num_products++;
}

// Function to find a product by its ID
Product* find_product_by_id(int id) {
    for (int i = 0; i < num_products; i++) {
        if (products[i].id == id) {
            return &products[i];
        }
    }
    return NULL;
}

// Function to print the inventory
void print_inventory() {
    printf("Product Inventory:\n");
    for (int i = 0; i < num_products; i++) {
        printf("Product %d:\n", products[i].id);
        printf("Name: %s\n", products[i].name);
        printf("Quantity: %d\n", products[i].quantity);
        printf("Price: %.2f\n\n", products[i].price);
    }
}

// Main function
int main() {
    // Create some products
    Product product1 = {1, "Apple", 10, 1.00};
    Product product2 = {2, "Orange", 5, 1.50};
    Product product3 = {3, "Banana", 15, 2.00};

    // Add the products to the inventory
    add_product(product1);
    add_product(product2);
    add_product(product3);

    // Print the inventory
    print_inventory();

    // Find a product by its ID
    Product* product = find_product_by_id(2);

    // Print the product's details
    if (product != NULL) {
        printf("Product found:\n");
        printf("Name: %s\n", product->name);
        printf("Quantity: %d\n", product->quantity);
        printf("Price: %.2f\n", product->price);
    } else {
        printf("Product not found.\n");
    }

    return 0;
}