//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the product structure
typedef struct product {
    int id;
    char name[50];
    int quantity;
    float price;
} product;

// Define the inventory array
product inventory[100];

// Initialize the inventory array
void init_inventory() {
    for (int i = 0; i < 100; i++) {
        inventory[i].id = 0;
        strcpy(inventory[i].name, "");
        inventory[i].quantity = 0;
        inventory[i].price = 0.0;
    }
}

// Add a product to the inventory
void add_product(int id, char *name, int quantity, float price) {
    // Check if the product already exists
    for (int i = 0; i < 100; i++) {
        if (inventory[i].id == id) {
            printf("Product %s already exists in inventory.\n", name);
            return;
        }
    }

    // Find the first empty slot in the inventory array
    int index = -1;
    for (int i = 0; i < 100; i++) {
        if (inventory[i].id == 0) {
            index = i;
            break;
        }
    }

    // If there is no empty slot, the inventory is full
    if (index == -1) {
        printf("Inventory is full.\n");
        return;
    }

    // Add the product to the inventory array
    inventory[index].id = id;
    strcpy(inventory[index].name, name);
    inventory[index].quantity = quantity;
    inventory[index].price = price;

    printf("Product %s added to inventory.\n", name);
}

// Remove a product from the inventory
void remove_product(int id) {
    // Find the product in the inventory array
    int index = -1;
    for (int i = 0; i < 100; i++) {
        if (inventory[i].id == id) {
            index = i;
            break;
        }
    }

    // If the product is not found, it is not in the inventory
    if (index == -1) {
        printf("Product not found in inventory.\n");
        return;
    }

    // Remove the product from the inventory array
    inventory[index].id = 0;
    strcpy(inventory[index].name, "");
    inventory[index].quantity = 0;
    inventory[index].price = 0.0;

    printf("Product %s removed from inventory.\n", inventory[index].name);
}

// Update a product in the inventory
void update_product(int id, char *name, int quantity, float price) {
    // Find the product in the inventory array
    int index = -1;
    for (int i = 0; i < 100; i++) {
        if (inventory[i].id == id) {
            index = i;
            break;
        }
    }

    // If the product is not found, it is not in the inventory
    if (index == -1) {
        printf("Product not found in inventory.\n");
        return;
    }

    // Update the product in the inventory array
    strcpy(inventory[index].name, name);
    inventory[index].quantity = quantity;
    inventory[index].price = price;

    printf("Product %s updated in inventory.\n", name);
}

// Search for a product in the inventory
void search_product(char *name) {
    // Find the product in the inventory array
    int index = -1;
    for (int i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the product is not found, it is not in the inventory
    if (index == -1) {
        printf("Product not found in inventory.\n");
        return;
    }

    // Print the product details
    printf("Product %s found in inventory.\n", name);
    printf("ID: %d\n", inventory[index].id);
    printf("Quantity: %d\n", inventory[index].quantity);
    printf("Price: %.2f\n", inventory[index].price);
}

// Print the inventory
void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < 100; i++) {
        if (inventory[i].id != 0) {
            printf("%s (%d) - %d units - $%.2f\n", inventory[i].name, inventory[i].id, inventory[i].quantity, inventory[i].price);
        }
    }
}

// Main function
int main() {
    // Initialize the inventory
    init_inventory();

    // Add some products to the inventory
    add_product(1, "Apple", 10, 1.00);
    add_product(2, "Orange", 15, 1.25);
    add_product(3, "Banana", 20, 1.50);
    add_product(4, "Grape", 25, 1.75);
    add_product(5, "Strawberry", 30, 2.00);

    // Print the inventory
    print_inventory();

    // Remove a product from the inventory
    remove_product(2);

    // Update a product in the inventory
    update_product(1, "Apple", 15, 1.20);

    // Search for a product in the inventory
    search_product("Banana");

    return 0;
}