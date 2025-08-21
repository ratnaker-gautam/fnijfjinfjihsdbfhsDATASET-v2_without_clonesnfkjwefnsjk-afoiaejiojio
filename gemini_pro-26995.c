//GEMINI-pro DATASET v1.0 Category: Product Inventory System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Product structure
struct product {
    char name[50];
    int quantity;
    float price;
};

// Function to add a product to the inventory
void add_product(struct product *inventory, int *product_count, char *name, int quantity, float price) {
    // Check if the inventory is full
    if (*product_count >= 100) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Add the product to the inventory
    strcpy(inventory[*product_count].name, name);
    inventory[*product_count].quantity = quantity;
    inventory[*product_count].price = price;

    // Increment the product count
    (*product_count)++;
}

// Function to remove a product from the inventory
void remove_product(struct product *inventory, int *product_count, char *name) {
    // Find the index of the product to be removed
    int index = -1;
    for (int i = 0; i < *product_count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the product was found
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Remove the product from the inventory
    for (int i = index; i < *product_count - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    // Decrement the product count
    (*product_count)--;
}

// Function to search for a product in the inventory
void search_product(struct product *inventory, int product_count, char *name) {
    // Find the index of the product to be searched
    int index = -1;
    for (int i = 0; i < product_count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the product was found
    if (index == -1) {
        printf("Error: Product not found.\n");
        return;
    }

    // Print the product details
    printf("Product Name: %s\n", inventory[index].name);
    printf("Quantity: %d\n", inventory[index].quantity);
    printf("Price: %.2f\n", inventory[index].price);
}

// Function to print the inventory
void print_inventory(struct product *inventory, int product_count) {
    printf("Inventory:\n");
    for (int i = 0; i < product_count; i++) {
        printf("%s\t%d\t%.2f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Main function
int main() {
    // Initialize the inventory
    struct product inventory[100];
    int product_count = 0;

    // Add some products to the inventory
    add_product(inventory, &product_count, "Apple", 100, 0.50);
    add_product(inventory, &product_count, "Orange", 50, 0.75);
    add_product(inventory, &product_count, "Banana", 25, 1.00);

    // Print the inventory
    print_inventory(inventory, product_count);

    // Remove a product from the inventory
    remove_product(inventory, &product_count, "Banana");

    // Search for a product in the inventory
    search_product(inventory, product_count, "Orange");

    return 0;
}