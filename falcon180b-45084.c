//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name, int quantity, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Cannot add more products.\n");
        return;
    }

    strcpy(products[num_products].name, name);
    products[num_products].quantity = quantity;
    products[num_products].price = price;

    num_products++;
}

void print_products() {
    printf("Product List:\n");
    for (int i = 0; i < num_products; i++) {
        printf("%s - Quantity: %d - Price: $%.2f\n", products[i].name, products[i].quantity, products[i].price);
    }
}

void search_product(char* name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            printf("Product found:\n");
            printf("Name: %s\n", products[i].name);
            printf("Quantity: %d\n", products[i].quantity);
            printf("Price: $%.2f\n", products[i].price);
            return;
        }
    }

    printf("Product not found.\n");
}

void update_product(char* name, int quantity, float price) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            products[i].quantity = quantity;
            products[i].price = price;

            printf("Product updated:\n");
            printf("Name: %s\n", products[i].name);
            printf("Quantity: %d\n", products[i].quantity);
            printf("Price: $%.2f\n", products[i].price);
            return;
        }
    }

    printf("Product not found.\n");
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

            printf("Product deleted:\n");
            printf("Name: %s\n", products[i].name);
            return;
        }
    }

    printf("Product not found.\n");
}

int main() {
    add_product("Apple", 100, 0.50);
    add_product("Banana", 50, 0.25);
    add_product("Orange", 75, 0.75);

    print_products();

    search_product("Banana");
    update_product("Banana", 25, 0.30);
    delete_product("Orange");

    print_products();

    return 0;
}