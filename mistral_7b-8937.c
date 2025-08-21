//MISTRAL-7B DATASET v1.0 Category: Medical Store Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 50
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 100

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Product;

typedef struct {
    Product products[MAX_PRODUCTS];
    int num_products;
} Store;

void add_product(Store *store, char *product_name, int quantity);
void print_store_inventory(Store store);

int main() {
    Store my_store = {0};

    add_product(&my_store, "Aspirin", 50);
    add_product(&my_store, "Bandages", 100);
    add_product(&my_store, "Ibuprofen", 75);

    print_store_inventory(my_store);

    return 0;
}

void add_product(Store *store, char *product_name, int quantity) {
    if (store->num_products < MAX_PRODUCTS) {
        strcpy(store->products[store->num_products].name, product_name);
        store->products[store->num_products].quantity = quantity;
        store->num_products++;
    } else {
        printf("Error: Maximum number of products reached.\n");
    }
}

void print_store_inventory(Store store) {
    printf("\nCurrent inventory:\n");

    for (int i = 0; i < store.num_products; i++) {
        printf("%s: %d\n", store.products[i].name, store.products[i].quantity);
    }
}