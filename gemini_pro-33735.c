//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store product data
typedef struct product {
    char name[50];
    int quantity;
    float price;
} product;

// Function to add a product to the inventory
void add_product(product *inventory, int *count, char *name, int quantity, float price) {
    // Check if the product already exists in the inventory
    for (int i = 0; i < *count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Product already exists, so just update the quantity
            inventory[i].quantity += quantity;
            return;
        }
    }

    // Product does not exist, so add it to the inventory
    strcpy(inventory[*count].name, name);
    inventory[*count].quantity = quantity;
    inventory[*count].price = price;
    (*count)++;
}

// Function to remove a product from the inventory
void remove_product(product *inventory, int *count, char *name) {
    // Find the product in the inventory
    int index = -1;
    for (int i = 0; i < *count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the product was found, remove it from the inventory
    if (index != -1) {
        for (int i = index; i < *count - 1; i++) {
            inventory[i] = inventory[i + 1];
        }
        (*count)--;
    }
}

// Function to print the inventory
void print_inventory(product *inventory, int count) {
    printf("Inventory:\n");
    for (int i = 0; i < count; i++) {
        printf("%s %d %.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Function to get the total value of the inventory
float get_total_value(product *inventory, int count) {
    float total_value = 0;
    for (int i = 0; i < count; i++) {
        total_value += inventory[i].quantity * inventory[i].price;
    }
    return total_value;
}

// Main function
int main() {
    // Create an array of products to store the inventory
    product inventory[100];

    // Initialize the inventory count to 0
    int count = 0;

    // Add some products to the inventory
    add_product(inventory, &count, "Photon Blaster", 10, 2000.00);
    add_product(inventory, &count, "Hyperspace Fuel", 50, 500.00);
    add_product(inventory, &count, "Quantum Computer", 1, 1000000.00);

    // Print the inventory
    print_inventory(inventory, count);

    // Get the total value of the inventory
    float total_value = get_total_value(inventory, count);

    // Print the total value of the inventory
    printf("Total value of the inventory: %.2f\n", total_value);

    // Remove a product from the inventory
    remove_product(inventory, &count, "Hyperspace Fuel");

    // Print the inventory
    print_inventory(inventory, count);

    return 0;
}