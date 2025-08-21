//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Define the maximum number of products that can be stored in the warehouse
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Define the structure of a customer order
typedef struct {
    int orderID;
    Product products[10];
    int numProducts;
} Order;

// Initialize the warehouse with some products
Product warehouse[MAX_PRODUCTS] = {
    {"Apple", 100, 1.00},
    {"Banana", 200, 0.50},
    {"Orange", 50, 0.75}
};

// Initialize the number of products in the warehouse
int numProducts = sizeof(warehouse) / sizeof(Product);

// Function to add a product to the warehouse
void addProduct(Product product) {
    if (numProducts < MAX_PRODUCTS) {
        warehouse[numProducts] = product;
        numProducts++;
    } else {
        printf("Warehouse is full.\n");
    }
}

// Function to remove a product from the warehouse
void removeProduct(int productID) {
    for (int i = 0; i < numProducts; i++) {
        if (warehouse[i].name == productID) {
            memmove(&warehouse[i], &warehouse[i+1], sizeof(Product) * (numProducts - i - 1));
            numProducts--;
            break;
        }
    }
}

// Function to update the quantity of a product in the warehouse
void updateProductQuantity(int productID, int newQuantity) {
    for (int i = 0; i < numProducts; i++) {
        if (warehouse[i].name == productID) {
            warehouse[i].quantity = newQuantity;
            break;
        }
    }
}

// Function to get the price of a product in the warehouse
float getProductPrice(int productID) {
    for (int i = 0; i < numProducts; i++) {
        if (warehouse[i].name == productID) {
            return warehouse[i].price;
        }
    }
    return -1;
}

// Function to place a customer order
void placeOrder(Order order) {
    for (int i = 0; i < order.numProducts; i++) {
        updateProductQuantity(order.products[i].name, order.products[i].quantity * -1);
    }
    printf("Order placed successfully.\n");
}

// Main function to test the warehouse management system
int main() {
    // Add some products to the warehouse
    addProduct((Product){"Grape", 75, 2.00});
    addProduct((Product){"Pear", 25, 1.50});

    // Remove a product from the warehouse
    removeProduct("Banana");

    // Update the quantity of a product in the warehouse
    updateProductQuantity("Apple", 150);

    // Place a customer order
    Order customerOrder = {1, {{ "Apple", 10, 1.00 }, { "Pear", 5, 1.50 }}, 2};
    placeOrder(customerOrder);

    // Get the price of a product in the warehouse
    float applePrice = getProductPrice("Apple");
    printf("Price of Apple: $%.2f\n", applePrice);

    return 0;
}