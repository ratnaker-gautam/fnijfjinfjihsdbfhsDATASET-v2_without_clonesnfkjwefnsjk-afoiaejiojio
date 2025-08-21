//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 30

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Product;

void print_products(Product* products, int num_products) {
    for (int i = 0; i < num_products; i++) {
        printf("%s - %d - %.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void add_product(Product* products, int* num_products, char* name, int quantity, float price) {
    if (*num_products >= MAX_PRODUCTS) {
        printf("Maximum number of products reached. Cannot add more.\n");
        return;
    }

    strcpy(products[*num_products].name, name);
    products[*num_products].quantity = quantity;
    products[*num_products].price = price;

    (*num_products)++;
}

void update_product(Product* products, int* num_products, char* name, int quantity, float price) {
    for (int i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            products[i].price = price;
            return;
        }
    }

    printf("Product not found. Cannot update.\n");
}

void delete_product(Product* products, int* num_products, char* name) {
    for (int i = 0; i < *num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i] = products[*num_products - 1];
            (*num_products)--;
            return;
        }
    }

    printf("Product not found. Cannot delete.\n");
}

int main() {
    Product products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, &num_products, "Apple", 10, 1.5);
    add_product(products, &num_products, "Orange", 15, 2.5);
    add_product(products, &num_products, "Banana", 20, 3.5);

    update_product(products, &num_products, "Orange", 10, 3.0);

    delete_product(products, &num_products, "Banana");

    print_products(products, num_products);

    return 0;
}