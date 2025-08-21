//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: artistic
// C Product Inventory System

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Product;

void print_products(Product products[], int num_products) {
    for (int i = 0; i < num_products; i++) {
        printf("%s: %d units at $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void add_product(Product products[], int* num_products, char* name, int quantity, float price) {
    Product product = {name, quantity, price};
    products[*num_products] = product;
    *num_products += 1;
}

void remove_product(Product products[], int* num_products, char* name) {
    for (int i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i] = products[*num_products - 1];
            *num_products -= 1;
            return;
        }
    }
}

void update_product(Product products[], int* num_products, char* name, int quantity, float price) {
    for (int i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            products[i].price = price;
            return;
        }
    }
}

int main() {
    Product products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, &num_products, "Apple", 10, 5.00);
    add_product(products, &num_products, "Banana", 5, 3.50);
    add_product(products, &num_products, "Orange", 15, 2.50);

    print_products(products, num_products);

    remove_product(products, &num_products, "Apple");
    update_product(products, &num_products, "Banana", 10, 4.00);

    print_products(products, num_products);

    return 0;
}