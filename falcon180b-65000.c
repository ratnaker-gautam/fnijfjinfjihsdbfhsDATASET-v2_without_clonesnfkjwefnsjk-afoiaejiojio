//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Donald Knuth
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of products that can be stored in the inventory
#define MAX_PRODUCTS 100

// Define the structure for a product
typedef struct {
    char name[50];
    int quantity;
    double price;
} Product;

// Declare the global inventory array
Product inventory[MAX_PRODUCTS];

// Declare the number of products currently in the inventory
int num_products = 0;

// Function to add a product to the inventory
void add_product(Product product) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full. Cannot add product.\n");
        return;
    }
    inventory[num_products] = product;
    num_products++;
}

// Function to remove a product from the inventory
void remove_product(int index) {
    if (index >= num_products || index < 0) {
        printf("Invalid product index.\n");
        return;
    }
    num_products--;
    for (int i = index; i < num_products; i++) {
        inventory[i] = inventory[i + 1];
    }
}

// Function to display the inventory
void display_inventory() {
    printf("Product Inventory:\n");
    printf("-------------------\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - %d units - $%.2f\n", i + 1, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Function to search for a product by name
int search_product_by_name(char* name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

// Function to search for a product by index
Product* search_product_by_index(int index) {
    if (index >= num_products || index < 0) {
        return NULL;
    }
    return &inventory[index];
}

int main() {
    // Initialize the inventory with some sample products
    add_product((Product){.name = "Apples",.quantity = 50,.price = 1.00});
    add_product((Product){.name = "Oranges",.quantity = 25,.price = 0.75});
    add_product((Product){.name = "Bananas",.quantity = 75,.price = 0.50});

    // Display the initial inventory
    display_inventory();

    // Search for a product by name
    int index = search_product_by_name("Bananas");
    if (index!= -1) {
        printf("Found product: %s\n", inventory[index].name);
    } else {
        printf("Product not found.\n");
    }

    // Search for a product by index
    Product* product = search_product_by_index(1);
    if (product!= NULL) {
        printf("Found product: %s\n", product->name);
    } else {
        printf("Product not found.\n");
    }

    // Remove a product from the inventory
    remove_product(1);

    // Display the updated inventory
    display_inventory();

    return 0;
}