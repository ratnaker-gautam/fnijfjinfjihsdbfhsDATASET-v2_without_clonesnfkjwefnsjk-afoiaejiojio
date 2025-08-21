//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: scientific
/*
 * Warehouse Management System in C
 *
 * This program is an example of a warehouse management system that can be used to manage the inventory of a retail store.
 * The program allows the user to add, remove, and view products in the warehouse, as well as view the total number of products and the total cost of all products in the warehouse.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define structure to store product information
struct Product {
    char name[100];
    int quantity;
    float price;
};

// Function to add a product to the warehouse
void addProduct(struct Product *product, char *name, int quantity, float price) {
    strcpy(product->name, name);
    product->quantity = quantity;
    product->price = price;
}

// Function to remove a product from the warehouse
void removeProduct(struct Product *product) {
    product->quantity = 0;
    product->price = 0;
}

// Function to view the total number of products in the warehouse
int totalProducts(struct Product *products, int numProducts) {
    int total = 0;
    for (int i = 0; i < numProducts; i++) {
        total += products[i].quantity;
    }
    return total;
}

// Function to view the total cost of all products in the warehouse
float totalCost(struct Product *products, int numProducts) {
    float total = 0;
    for (int i = 0; i < numProducts; i++) {
        total += products[i].quantity * products[i].price;
    }
    return total;
}

// Function to view a specific product in the warehouse
void viewProduct(struct Product *product) {
    printf("Name: %s\n", product->name);
    printf("Quantity: %d\n", product->quantity);
    printf("Price: $%.2f\n", product->price);
}

int main() {
    // Define the warehouse and products
    struct Product products[100];
    int numProducts = 0;

    // Add products to the warehouse
    addProduct(&products[numProducts], "Product 1", 10, 10.00);
    numProducts++;
    addProduct(&products[numProducts], "Product 2", 20, 20.00);
    numProducts++;
    addProduct(&products[numProducts], "Product 3", 30, 30.00);
    numProducts++;

    // Remove products from the warehouse
    removeProduct(&products[1]);
    removeProduct(&products[2]);

    // View the total number of products in the warehouse
    int total = totalProducts(products, numProducts);
    printf("Total number of products: %d\n", total);

    // View the total cost of all products in the warehouse
    float cost = totalCost(products, numProducts);
    printf("Total cost of all products: $%.2f\n", cost);

    // View a specific product in the warehouse
    viewProduct(&products[0]);

    return 0;
}