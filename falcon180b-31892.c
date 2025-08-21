//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of products
#define MAX_PRODUCTS 100

// Define the structure of a product
typedef struct {
    char name[50];
    int quantity;
    float price;
} Product;

// Initialize the product inventory
Product inventory[MAX_PRODUCTS];
int num_products = 0;

// Function to add a product to the inventory
void add_product(char* name, int quantity, float price) {
    if (num_products >= MAX_PRODUCTS) {
        printf("Inventory is full.\n");
        return;
    }

    strcpy(inventory[num_products].name, name);
    inventory[num_products].quantity = quantity;
    inventory[num_products].price = price;

    num_products++;
}

// Function to remove a product from the inventory
void remove_product(int index) {
    if (index >= 0 && index < num_products) {
        num_products--;

        for (int i = index; i < num_products; i++) {
            strcpy(inventory[i].name, inventory[i+1].name);
            inventory[i].quantity = inventory[i+1].quantity;
            inventory[i].price = inventory[i+1].price;
        }
    } else {
        printf("Invalid product index.\n");
    }
}

// Function to update the quantity of a product
void update_quantity(int index, int new_quantity) {
    if (index >= 0 && index < num_products) {
        inventory[index].quantity = new_quantity;
    } else {
        printf("Invalid product index.\n");
    }
}

// Function to update the price of a product
void update_price(int index, float new_price) {
    if (index >= 0 && index < num_products) {
        inventory[index].price = new_price;
    } else {
        printf("Invalid product index.\n");
    }
}

// Function to display the product inventory
void display_inventory() {
    printf("Product Inventory:\n");

    for (int i = 0; i < num_products; i++) {
        printf("%d. %s - %d units - $%.2f\n", i+1, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Main function
int main() {
    add_product("Apples", 100, 0.50);
    add_product("Oranges", 200, 0.75);
    add_product("Bananas", 50, 0.25);

    display_inventory();

    update_quantity(0, 75);
    update_price(2, 0.30);

    display_inventory();

    remove_product(1);

    display_inventory();

    return 0;
}