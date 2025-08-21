//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 200
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(Product* product) {
    if (num_products == MAX_PRODUCTS) {
        printf("Error: Maximum number of products reached.\n");
        return;
    }
    strcpy(products[num_products].name, product->name);
    strcpy(products[num_products].description, product->description);
    products[num_products].quantity = product->quantity;
    num_products++;
}

void remove_product(char* name) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            num_products--;
            memmove(&products[i], &products[i+1], sizeof(Product) * (num_products - i));
            break;
        }
    }
}

void update_product(char* name, int quantity) {
    int i;
    for (i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            break;
        }
    }
}

void display_products() {
    int i;
    for (i = 0; i < num_products; i++) {
        printf("%s: %s (%d)\n", products[i].name, products[i].description, products[i].quantity);
    }
}

int main() {
    Product new_product = {
       .name = "Test Product",
       .description = "This is a test product.",
       .quantity = 5
    };
    add_product(&new_product);
    display_products();
    remove_product("Test Product");
    display_products();
    update_product("Test Product", 10);
    display_products();
    return 0;
}