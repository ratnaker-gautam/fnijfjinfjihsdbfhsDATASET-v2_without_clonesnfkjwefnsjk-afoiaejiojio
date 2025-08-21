//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
typedef struct Product {
    int id;
    char name[50];
    float price;
    int quantity;
} Product;

// Array of products
Product products[100];

// Number of products in the array
int num_products = 0;

// Function to add a product to the inventory
void add_product(Product product) {
    // Check if the array is full
    if (num_products == 100) {
        printf("Inventory is full. Cannot add more products.\n");
        return;
    }

    // Add the product to the array
    products[num_products] = product;
    num_products++;
}

// Function to search for a product by ID
Product* search_product_by_id(int id) {
    // Iterate over the array of products
    for (int i = 0; i < num_products; i++) {
        // Check if the product ID matches the given ID
        if (products[i].id == id) {
            // Return the product
            return &products[i];
        }
    }

    // Product not found
    return NULL;
}

// Function to search for a product by name
Product* search_product_by_name(char* name) {
    // Iterate over the array of products
    for (int i = 0; i < num_products; i++) {
        // Check if the product name matches the given name
        if (strcmp(products[i].name, name) == 0) {
            // Return the product
            return &products[i];
        }
    }

    // Product not found
    return NULL;
}

// Function to print the inventory
void print_inventory() {
    // Print the header
    printf("Product Inventory:\n");
    printf("-----------------------------------------------------\n");
    printf("%-10s %-20s %-10s %-10s\n", "ID", "Name", "Price", "Quantity");
    printf("-----------------------------------------------------\n");

    // Iterate over the array of products
    for (int i = 0; i < num_products; i++) {
        // Print the product information
        printf("%-10d %-20s %-10.2f %-10d\n", products[i].id, products[i].name, products[i].price, products[i].quantity);
    }

    // Print the footer
    printf("-----------------------------------------------------\n");
}

// Main function
int main() {
    // Add some products to the inventory
    Product product1 = {1, "Apple", 1.0, 10};
    add_product(product1);
    Product product2 = {2, "Orange", 1.5, 15};
    add_product(product2);
    Product product3 = {3, "Banana", 2.0, 20};
    add_product(product3);

    // Print the inventory
    print_inventory();

    // Search for a product by ID
    int id = 2;
    Product* product = search_product_by_id(id);
    if (product) {
        printf("Product found:\n");
        printf("ID: %d\n", product->id);
        printf("Name: %s\n", product->name);
        printf("Price: %.2f\n", product->price);
        printf("Quantity: %d\n", product->quantity);
    } else {
        printf("Product not found.\n");
    }

    // Search for a product by name
    char* name = "Banana";
    product = search_product_by_name(name);
    if (product) {
        printf("Product found:\n");
        printf("ID: %d\n", product->id);
        printf("Name: %s\n", product->name);
        printf("Price: %.2f\n", product->price);
        printf("Quantity: %d\n", product->quantity);
    } else {
        printf("Product not found.\n");
    }

    return 0;
}