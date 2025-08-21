//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store product information
typedef struct product {
    int id;
    char name[50];
    int quantity;
    float price;
} product_t;

// Array to store products
product_t products[100];

// Current number of products in the array
int num_products = 0;

// Function to add a new product to the array
void add_product(product_t product) {
    // Check if the array is full
    if (num_products >= 100) {
        printf("Error: Product array is full.\n");
        return;
    }

    // Add the product to the array
    products[num_products] = product;
    num_products++;
}

// Function to delete a product from the array
void delete_product(int id) {
    // Find the product with the given ID
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (products[i].id == id) {
            index = i;
            break;
        }
    }

    // Check if the product was found
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Delete the product from the array
    for (int i = index; i < num_products - 1; i++) {
        products[i] = products[i + 1];
    }
    num_products--;
}

// Function to update a product in the array
void update_product(product_t product) {
    // Find the product with the given ID
    int index = -1;
    for (int i = 0; i < num_products; i++) {
        if (products[i].id == product.id) {
            index = i;
            break;
        }
    }

    // Check if the product was found
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Update the product in the array
    products[index] = product;
}

// Function to print the products in the array
void print_products() {
    printf("Products:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d %s %d %f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
}

// Main function
int main() {
    // Add some products to the array
    product_t product1 = {1, "Product 1", 10, 10.0};
    add_product(product1);
    product_t product2 = {2, "Product 2", 20, 20.0};
    add_product(product2);
    product_t product3 = {3, "Product 3", 30, 30.0};
    add_product(product3);

    // Print the products in the array
    print_products();

    // Delete a product from the array
    delete_product(2);

    // Print the products in the array
    print_products();

    // Update a product in the array
    product_t product4 = {1, "Product 1", 40, 40.0};
    update_product(product4);

    // Print the products in the array
    print_products();

    return 0;
}