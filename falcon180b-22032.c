//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_SIZE 50
#define MAX_DESCRIPTION_SIZE 100
#define MAX_QUANTITY 1000
#define MAX_PRICE 1000000

typedef struct {
    char name[MAX_NAME_SIZE];
    char description[MAX_DESCRIPTION_SIZE];
    int quantity;
    double price;
} product_t;

int main() {
    product_t products[MAX_PRODUCTS];
    int num_products = 0;

    // Add a product
    product_t new_product = {"Test Product", "This is a test product.", 10, 100.0};
    add_product(&products, &num_products, new_product);

    // Print all products
    print_products(products, num_products);

    // Remove a product
    remove_product(&products, &num_products, 0);

    // Print all products
    print_products(products, num_products);

    return 0;
}

void add_product(product_t *products, int *num_products, product_t new_product) {
    if (*num_products >= MAX_PRODUCTS) {
        printf("Error: Cannot add more products.\n");
        return;
    }

    strcpy(products[*num_products].name, new_product.name);
    strcpy(products[*num_products].description, new_product.description);
    products[*num_products].quantity = new_product.quantity;
    products[*num_products].price = new_product.price;

    (*num_products)++;
}

void remove_product(product_t *products, int *num_products, int index) {
    if (index >= *num_products || index < 0) {
        printf("Error: Invalid product index.\n");
        return;
    }

    (*num_products)--;

    for (int i = index; i < *num_products; i++) {
        strcpy(products[i].name, products[i+1].name);
        strcpy(products[i].description, products[i+1].description);
        products[i].quantity = products[i+1].quantity;
        products[i].price = products[i+1].price;
    }
}

void print_products(product_t products[], int num_products) {
    printf("Product Name\tDescription\tQuantity\tPrice\n");

    for (int i = 0; i < num_products; i++) {
        printf("%-20s\t%-40s\t%d\t$%.2f\n", products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}