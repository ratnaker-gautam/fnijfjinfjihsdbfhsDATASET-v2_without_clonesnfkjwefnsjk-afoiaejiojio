//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_PRODUCTS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} product;

product inventory[MAX_PRODUCTS];
int num_products = 0;

void add_product(char *name, int quantity, float price) {
    if (num_products < MAX_PRODUCTS) {
        strcpy(inventory[num_products].name, name);
        inventory[num_products].quantity = quantity;
        inventory[num_products].price = price;
        num_products++;
    } else {
        printf("Error: Inventory is full!\n");
    }
}

void remove_product(char *name) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i] = inventory[num_products - 1];
            num_products--;
            break;
        }
    }

    if (i == num_products) {
        printf("Error: Product not found!\n");
    }
}

void update_product(char *name, int quantity, float price) {
    int i;

    for (i = 0; i < num_products; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = quantity;
            inventory[i].price = price;
            break;
        }
    }

    if (i == num_products) {
        printf("Error: Product not found!\n");
    }
}

void print_inventory() {
    int i;

    printf("Inventory:\n");
    printf("------------------------------------------------------------------------------------------------------------------\n");
    printf("| %-30s | %-10s | %-10s |\n", "Name", "Quantity", "Price");
    printf("------------------------------------------------------------------------------------------------------------------\n");
    for (i = 0; i < num_products; i++) {
        printf("| %-30s | %-10d | %-10.2f |\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
    printf("------------------------------------------------------------------------------------------------------------------\n");
}

int main() {
    // Add some products to the inventory
    add_product("Apple", 10, 0.50);
    add_product("Orange", 20, 0.75);
    add_product("Banana", 30, 1.00);
    add_product("Grape", 40, 1.50);

    // Print the inventory
    print_inventory();

    // Update the quantity of apples
    update_product("Apple", 20, 0.50);

    // Print the inventory again
    print_inventory();

    // Remove the oranges
    remove_product("Orange");

    // Print the inventory one last time
    print_inventory();

    return 0;
}