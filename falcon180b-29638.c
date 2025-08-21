//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 10000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_PRICE 1000000
#define MAX_QUANTITY 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
} Product;

Product products[MAX_PRODUCTS];
int product_count = 0;

void add_product(char *name, char *description, int quantity, float price) {
    if (product_count >= MAX_PRODUCTS) {
        printf("Error: Product limit reached.\n");
        return;
    }

    strncpy(products[product_count].name, name, MAX_NAME_LENGTH);
    strncpy(products[product_count].description, description, MAX_DESCRIPTION_LENGTH);
    products[product_count].quantity = quantity;
    products[product_count].price = price;

    product_count++;
}

void remove_product(int index) {
    if (index < 0 || index >= product_count) {
        printf("Error: Invalid product index.\n");
        return;
    }

    product_count--;
    memmove(&products[index], &products[index + 1], sizeof(Product) * (product_count - index));
}

void update_product(int index, char *name, char *description, int quantity, float price) {
    if (index < 0 || index >= product_count) {
        printf("Error: Invalid product index.\n");
        return;
    }

    strncpy(products[index].name, name, MAX_NAME_LENGTH);
    strncpy(products[index].description, description, MAX_DESCRIPTION_LENGTH);
    products[index].quantity = quantity;
    products[index].price = price;
}

void view_products() {
    printf("Product ID\tName\tDescription\tQuantity\tPrice\n");

    for (int i = 0; i < product_count; i++) {
        printf("%d\t%s\t%s\t%d\t%.2f\n", i + 1, products[i].name, products[i].description, products[i].quantity, products[i].price);
    }
}

int main() {
    add_product("Product 1", "This is product 1", 100, 10.00);
    add_product("Product 2", "This is product 2", 200, 20.00);
    add_product("Product 3", "This is product 3", 300, 30.00);

    view_products();

    remove_product(1);

    view_products();

    update_product(0, "Updated Product 1", "This is updated product 1", 500, 15.00);

    view_products();

    return 0;
}