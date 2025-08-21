//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: mathematical
#include <stdio.h>
#include <stdlib.h>
#include <math.h>

#define MAX_PRODUCTS 100

typedef struct product {
    char name[50];
    int quantity;
    double price;
} product_t;

product_t products[MAX_PRODUCTS];

void add_product(char name[], int quantity, double price) {
    int i = 0;
    while (i < MAX_PRODUCTS && strcmp(products[i].name, name)!= 0) {
        i++;
    }
    if (i == MAX_PRODUCTS) {
        printf("Error: Maximum product limit reached.\n");
        return;
    }
    strcpy(products[i].name, name);
    products[i].quantity = quantity;
    products[i].price = price;
}

void display_products() {
    int i = 0;
    while (i < MAX_PRODUCTS) {
        printf("%s\t%d\t$%.2f\n", products[i].name, products[i].quantity, products[i].price);
        i++;
    }
}

void update_price(char name[], double new_price) {
    int i = 0;
    while (i < MAX_PRODUCTS && strcmp(products[i].name, name)!= 0) {
        i++;
    }
    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }
    products[i].price = new_price;
}

void update_quantity(char name[], int new_quantity) {
    int i = 0;
    while (i < MAX_PRODUCTS && strcmp(products[i].name, name)!= 0) {
        i++;
    }
    if (i == MAX_PRODUCTS) {
        printf("Error: Product not found.\n");
        return;
    }
    products[i].quantity = new_quantity;
}

void calculate_total_value() {
    double total_value = 0.0;
    int i = 0;
    while (i < MAX_PRODUCTS) {
        total_value += products[i].quantity * products[i].price;
        i++;
    }
    printf("Total inventory value: $%.2f\n", total_value);
}

int main() {
    add_product("Apple", 100, 0.50);
    add_product("Banana", 50, 0.25);
    add_product("Orange", 150, 0.75);
    display_products();
    update_price("Apple", 0.60);
    update_quantity("Banana", 75);
    display_products();
    calculate_total_value();
    return 0;
}