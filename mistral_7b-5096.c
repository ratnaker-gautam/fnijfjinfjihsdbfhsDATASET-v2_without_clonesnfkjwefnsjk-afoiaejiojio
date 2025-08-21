//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_PRODUCTS 100

typedef struct Product {
    char name[50];
    int stock;
    float price;
} Product;

Product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(const char *name, int quantity, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    strcpy(inventory[num_products].name, name);
    inventory[num_products].stock = quantity;
    inventory[num_products].price = price;

    num_products++;
}

void remove_product(const char *name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            for (int j = i; j < num_products - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            num_products--;
            return;
        }
    }

    printf("Error: Product not found in inventory.\n");
}

void display_inventory() {
    printf("\nCurrent Inventory:\n");
    printf("%-20s %-10s %-10s\n", "Product Name", "Stock Quantity", "Price");

    for (int i = 0; i < num_products; i++) {
        printf("%-20s %-10d %-10.2f\n", inventory[i].name, inventory[i].stock, inventory[i].price);
    }
}

Product *search_product(const char *name) {
    for (int i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return &inventory[i];
        }
    }

    return NULL;
}

void update_stock(const char *name, int quantity) {
    Product *product = search_product(name);

    if (product == NULL) {
        printf("Error: Product not found in inventory.\n");
        return;
    }

    product->stock += quantity;
}

float total_inventory_value() {
    float total = 0.0;

    for (int i = 0; i < num_products; i++) {
        total += inventory[i].stock * inventory[i].price;
    }

    return total;
}

int main() {
    add_product("Laptop", 10, 899.99);
    add_product("Monitor", 5, 399.99);
    add_product("Keyboard", 20, 29.99);

    display_inventory();

    remove_product("Monitor");

    update_stock("Keyboard", 5);

    printf("\nTotal Inventory Value: $%.2f\n", total_inventory_value());

    return 0;
}