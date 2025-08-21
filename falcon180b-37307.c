//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_DESCRIPTION_LENGTH 100
#define MAX_PRICE_LENGTH 10

// Structure for a product
typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    char price[MAX_PRICE_LENGTH];
} Product;

// Function to add a product to the inventory
void add_product(Product products[], int num_products, char* name, char* description, char* price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full. Cannot add more products.\n");
        return;
    }

    strcpy(products[num_products].name, name);
    strcpy(products[num_products].description, description);
    strcpy(products[num_products].price, price);

    num_products++;
}

// Function to display all products in the inventory
void display_products(Product products[], int num_products) {
    printf("Product Inventory:\n");
    printf("------------------\n");

    for (int i = 0; i < num_products; i++) {
        printf("Product %d:\n", i+1);
        printf("Name: %s\n", products[i].name);
        printf("Description: %s\n", products[i].description);
        printf("Price: $%s\n\n", products[i].price);
    }
}

// Function to search for a product by name
int search_product_by_name(Product products[], int num_products, char* name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(products[i].name, name) == 0) {
            return i;
        }
    }

    return -1;
}

int main() {
    Product inventory[MAX_PRODUCTS];
    int num_products = 0;

    add_product(inventory, num_products, "Apple", "Fresh and juicy", "1.99");
    add_product(inventory, num_products, "Banana", "Organic and ripe", "0.99");
    add_product(inventory, num_products, "Orange", "Sweet and tangy", "1.49");

    display_products(inventory, num_products);

    int product_index = search_product_by_name(inventory, num_products, "Banana");

    if (product_index!= -1) {
        printf("Found product \"%s\" at index %d\n", inventory[product_index].name, product_index);
    } else {
        printf("Product not found.\n");
    }

    return 0;
}