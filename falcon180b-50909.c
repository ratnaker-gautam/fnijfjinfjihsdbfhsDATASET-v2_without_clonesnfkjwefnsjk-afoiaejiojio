//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_PRICE 1000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    float price;
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int num_products = 0;

void add_product(char* name, char* description, float price, int quantity) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Cannot add more products.\n");
        return;
    }

    strcpy(products[num_products].name, name);
    strcpy(products[num_products].description, description);
    products[num_products].price = price;
    products[num_products].quantity = quantity;

    num_products++;
}

void remove_product(int index) {
    if (index < 0 || index >= num_products) {
        printf("Error: Invalid product index.\n");
        return;
    }

    num_products--;
    for (int i = index; i < num_products; i++) {
        strcpy(products[i].name, products[i + 1].name);
        strcpy(products[i].description, products[i + 1].description);
        products[i].price = products[i + 1].price;
        products[i].quantity = products[i + 1].quantity;
    }
}

void update_product(int index, char* name, char* description, float price, int quantity) {
    if (index < 0 || index >= num_products) {
        printf("Error: Invalid product index.\n");
        return;
    }

    strcpy(products[index].name, name);
    strcpy(products[index].description, description);
    products[index].price = price;
    products[index].quantity = quantity;
}

void display_products() {
    printf("Product Name\tDescription\tPrice\tQuantity\n");
    for (int i = 0; i < num_products; i++) {
        printf("%-50s\t%s\t\t$%.2f\t\t%d\n", products[i].name, products[i].description, products[i].price, products[i].quantity);
    }
}

int main() {
    add_product("Apple", "Fresh and juicy", 0.99, 50);
    add_product("Banana", "Yellow and sweet", 1.49, 25);
    add_product("Orange", "Citrusy and tangy", 0.99, 75);

    display_products();

    remove_product(1);

    display_products();

    update_product(0, "Red Delicious Apple", "Crisp and sweet", 1.29, 30);

    display_products();

    return 0;
}