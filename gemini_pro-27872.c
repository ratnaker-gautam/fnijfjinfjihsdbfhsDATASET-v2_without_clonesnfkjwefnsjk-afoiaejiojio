//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

void add_product(product *products, int *num_products, product new_product);
void remove_product(product *products, int *num_products, char *product_name);
void update_product(product *products, int num_products, char *product_name, product updated_product);
void list_products(product *products, int num_products);

int main() {
    product products[MAX_PRODUCTS];
    int num_products = 0;

    // Add some products to the warehouse
    add_product(products, &num_products, (product) {"Apple", 10, 0.50});
    add_product(products, &num_products, (product) {"Orange", 5, 0.75});
    add_product(products, &num_products, (product) {"Banana", 15, 1.00});

    // List the products in the warehouse
    list_products(products, num_products);

    // Remove an apple from the warehouse
    remove_product(products, &num_products, "Apple");

    // Update the price of an orange
    update_product(products, num_products, "Orange", (product) {"Orange", 5, 0.80});

    // List the updated products in the warehouse
    list_products(products, num_products);

    return 0;
}

void add_product(product *products, int *num_products, product new_product) {
    if (*num_products >= MAX_PRODUCTS) {
        printf("The warehouse is full!\n");
        return;
    }

    products[*num_products] = new_product;
    (*num_products)++;
}

void remove_product(product *products, int *num_products, char *product_name) {
    int i;

    for (i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, product_name) == 0) {
            products[i] = products[*num_products - 1];
            (*num_products)--;
            return;
        }
    }

    printf("The product %s was not found in the warehouse.\n", product_name);
}

void update_product(product *products, int num_products, char *product_name, product updated_product) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, product_name) == 0) {
            products[i] = updated_product;
            return;
        }
    }

    printf("The product %s was not found in the warehouse.\n", product_name);
}

void list_products(product *products, int num_products) {
    int i;

    printf("Products in the warehouse:\n");
    for (i = 0; i < num_products; i++) {
        printf("%s: %d units at $%.2f per unit\n", products[i].name, products[i].quantity, products[i].price);
    }
}