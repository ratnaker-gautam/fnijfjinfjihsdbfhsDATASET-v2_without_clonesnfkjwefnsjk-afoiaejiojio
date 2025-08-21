//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200
#define MAX_PRICE_LENGTH 10
#define MAX_QUANTITY_LENGTH 10

struct product {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char price[MAX_PRICE_LENGTH];
    char quantity[MAX_QUANTITY_LENGTH];
};

void add_product(struct product* products, int num_products, char* name, char* description, char* price, char* quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }

    strncpy(products[num_products].name, name, MAX_NAME_LENGTH);
    strncpy(products[num_products].description, description, MAX_DESCRIPTION_LENGTH);
    strncpy(products[num_products].price, price, MAX_PRICE_LENGTH);
    strncpy(products[num_products].quantity, quantity, MAX_QUANTITY_LENGTH);

    num_products++;
}

void remove_product(struct product* products, int num_products, int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: Invalid product index.\n");
        return;
    }

    num_products--;
    for (int i = index; i < num_products; i++) {
        products[i] = products[i + 1];
    }
}

void display_products(struct product* products, int num_products) {
    printf("Product List:\n");
    for (int i = 0; i < num_products; i++) {
        printf("Index: %d\n", i);
        printf("Name: %s\n", products[i].name);
        printf("Description: %s\n", products[i].description);
        printf("Price: $%s\n", products[i].price);
        printf("Quantity: %s\n\n", products[i].quantity);
    }
}

int main() {
    struct product products[MAX_PRODUCTS];
    int num_products = 0;

    add_product(products, num_products, "Product 1", "This is product 1", "10.00", "10");
    add_product(products, num_products, "Product 2", "This is product 2", "20.00", "5");
    add_product(products, num_products, "Product 3", "This is product 3", "30.00", "1");

    display_products(products, num_products);

    remove_product(products, num_products, 1);

    display_products(products, num_products);

    return 0;
}