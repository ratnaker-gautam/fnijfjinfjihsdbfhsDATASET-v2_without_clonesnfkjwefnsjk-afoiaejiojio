//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000
#define MAX_PRICE 1000.00

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    double price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name, int quantity, double price) {
    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;
    num_products++;
}

void display_products() {
    printf("Product Name\tQuantity\tPrice\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s\t\t%d\t\t%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void search_product(char* name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product %s found!\n", name);
            printf("Quantity: %d\n", products[i].quantity);
            printf("Price: $%.2f\n", products[i].price);
            return;
        }
    }
    printf("Product %s not found.\n", name);
}

void update_product(char* name, int quantity, double price) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            products[i].price = price;
            printf("Product %s updated.\n", name);
            return;
        }
    }
    printf("Product %s not found.\n", name);
}

void delete_product(char* name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            for (int j = i; j < num_products - 1; j++) {
                strcpy(products[j].name, products[j + 1].name);
                products[j].quantity = products[j + 1].quantity;
                products[j].price = products[j + 1].price;
            }
            num_products--;
            printf("Product %s deleted.\n", name);
            return;
        }
    }
    printf("Product %s not found.\n", name);
}

int main() {
    add_product("Apple", 100, 0.50);
    add_product("Banana", 200, 0.25);
    add_product("Orange", 300, 0.75);

    display_products();

    search_product("Banana");
    update_product("Banana", 150, 0.30);
    delete_product("Orange");

    display_products();

    return 0;
}