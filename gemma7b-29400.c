//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

// Define the product inventory structure
typedef struct product_inventory {
    char name[20];
    int quantity;
    float price;
} product_inventory;

// Define the product inventory list
product_inventory inventory[100];

// Function to add a product to the inventory
void add_product(char *name, int quantity, float price) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (inventory[i].name[0] == '\0') {
            strcpy(inventory[i].name, name);
            inventory[i].quantity = quantity;
            inventory[i].price = price;
            return;
        }
    }

    // If no empty slot found, expand the inventory
    printf("Error: Inventory full!\n");
}

// Function to find a product in the inventory
product_inventory *find_product(char *name) {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            return &inventory[i];
        }
    }

    // Product not found
    return NULL;
}

// Function to update the quantity of a product
void update_quantity(char *name, int quantity) {
    product_inventory *product = find_product(name);
    if (product) {
        product->quantity = quantity;
    } else {
        printf("Error: Product not found.\n");
    }
}

// Function to display the inventory
void display_inventory() {
    int i = 0;
    for (i = 0; i < 100; i++) {
        if (inventory[i].name[0] != '\0') {
            printf("%s: %d, $%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

int main() {
    add_product("Apple", 10, 1.20);
    add_product("Banana", 5, 0.80);
    add_product("Orange", 7, 0.90);

    update_quantity("Apple", 15);

    display_inventory();

    return 0;
}