//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct product {
    int id;
    char name[50];
    int quantity;
    float price;
} product;

product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(product p) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Product inventory is full.\n");
        return;
    }

    products[num_products++] = p;
}

void print_products() {
    printf("Product Inventory:\n");
    printf("--------------------\n");
    printf("%-10s %-20s %-10s %-10s\n", "ID", "Name", "Quantity", "Price");
    printf("--------------------\n");
    for (int i = 0; i < num_products; i++) {
        printf("%-10d %-20s %-10d %-10.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
    printf("--------------------\n");
}

void search_product(int id) {
    for (int i = 0; i < num_products; i++) {
        if (products[i].id == id) {
            printf("Product found:\n");
            printf("--------------------\n");
            printf("%-10s %-20s %-10s %-10s\n", "ID", "Name", "Quantity", "Price");
            printf("--------------------\n");
            printf("%-10d %-20s %-10d %-10.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
            printf("--------------------\n");
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void update_product(product p) {
    for (int i = 0; i < num_products; i++) {
        if (products[i].id == p.id) {
            products[i] = p;
            printf("Product updated successfully.\n");
            return;
        }
    }

    printf("Error: Product not found.\n");
}

void delete_product(int id) {
    for (int i = 0; i < num_products; i++) {
        if (products[i].id == id) {
            for (int j = i; j < num_products - 1; j++) {
                products[j] = products[j + 1];
            }

            num_products--;
            printf("Product deleted successfully.\n");
            return;
        }
    }

    printf("Error: Product not found.\n");
}

int main() {
    // Add some sample products to the inventory.
    product p1 = {1, "Apple", 10, 1.00};
    add_product(p1);

    product p2 = {2, "Orange", 5, 1.25};
    add_product(p2);

    product p3 = {3, "Banana", 15, 0.75};
    add_product(p3);

    // Print the product inventory.
    print_products();

    // Search for a product.
    search_product(2);

    // Update a product.
    product p4 = {2, "Orange", 8, 1.30};
    update_product(p4);

    // Print the updated product inventory.
    print_products();

    // Delete a product.
    delete_product(3);

    // Print the updated product inventory.
    print_products();

    return 0;
}