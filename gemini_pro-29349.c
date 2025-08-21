//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PRODUCTS 100

typedef struct {
    int id;
    char *name;
    int quantity;
    double price;
} product;

product products[MAX_PRODUCTS];
int num_products = 0;

int main() {
    // Initialize the product inventory system
    for (int i = 0; i < MAX_PRODUCTS; i++) {
        products[i].id = 0;
        products[i].name = NULL;
        products[i].quantity = 0;
        products[i].price = 0.0;
    }

    // Add some products to the inventory
    product p1 = {1, "Product 1", 10, 10.0};
    product p2 = {2, "Product 2", 20, 20.0};
    product p3 = {3, "Product 3", 30, 30.0};
    add_product(&p1);
    add_product(&p2);
    add_product(&p3);

    // Print the product inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product(2);

    // Print the product inventory
    print_inventory();

    return 0;
}

void add_product(product *p) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Product inventory is full.\n");
        return;
    }

    products[num_products++] = *p;
}

void remove_product(int id) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (products[i].id == id) {
            break;
        }
    }

    if (i == num_products) {
        printf("Error: Product not found.\n");
        return;
    }

    for (int j = i; j < num_products - 1; j++) {
        products[j] = products[j + 1];
    }

    num_products--;
}

void print_inventory() {
    printf("Product Inventory\n");
    printf("------------------\n");
    for (int i = 0; i < num_products; i++) {
        printf("%d %s %d %.2f\n", products[i].id, products[i].name, products[i].quantity, products[i].price);
    }
    printf("\n");
}