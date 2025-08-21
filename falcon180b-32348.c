//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_PRICE 1000000
#define MAX_QUANTITY 10000

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int price;
    int quantity;
} Product;

Product products[MAX_PRODUCTS];
int number_of_products = 0;

void add_product(Product* product) {
    if (number_of_products >= MAX_PRODUCTS) {
        printf("Error: Cannot add more products.\n");
        return;
    }
    strcpy(product->name, "");
    strcpy(product->description, "");
    product->price = 0;
    product->quantity = 0;
    products[number_of_products++] = *product;
}

void remove_product(int index) {
    if (index < 0 || index >= number_of_products) {
        printf("Error: Invalid product index.\n");
        return;
    }
    number_of_products--;
    for (int i = index; i < number_of_products; i++) {
        products[i] = products[i + 1];
    }
}

void display_products() {
    printf("Product Name\tDescription\tPrice\tQuantity\n");
    for (int i = 0; i < number_of_products; i++) {
        printf("%-50s%-100s%d\t%d\n", products[i].name, products[i].description, products[i].price, products[i].quantity);
    }
}

void search_product(char* name) {
    for (int i = 0; i < number_of_products; i++) {
        if (strcmp(name, products[i].name) == 0) {
            printf("Product found:\n");
            printf("Name: %s\n", products[i].name);
            printf("Description: %s\n", products[i].description);
            printf("Price: %d\n", products[i].price);
            printf("Quantity: %d\n", products[i].quantity);
            return;
        }
    }
    printf("Product not found.\n");
}

int main() {
    add_product(&(Product){ 0 });
    add_product(&(Product){ 0 });
    add_product(&(Product){ 0 });
    display_products();
    search_product("Product 1");
    remove_product(1);
    display_products();
    return 0;
}