//Code Llama-13B DATASET v1.0 Category: Product Inventory System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a product
struct product {
    char name[50];
    int quantity;
    float price;
};

// Function to add a product to the inventory
void add_product(struct product *inventory, int *count, char *name, int quantity, float price) {
    // Check if the inventory is full
    if (*count >= 10) {
        printf("Inventory is full.\n");
        return;
    }

    // Add the product to the inventory
    strcpy(inventory[*count].name, name);
    inventory[*count].quantity = quantity;
    inventory[*count].price = price;
    (*count)++;
}

// Function to remove a product from the inventory
void remove_product(struct product *inventory, int *count, char *name) {
    // Check if the product is in the inventory
    int i;
    for (i = 0; i < *count; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            break;
        }
    }
    if (i == *count) {
        printf("Product not found.\n");
        return;
    }

    // Remove the product from the inventory
    for (int j = i; j < *count - 1; j++) {
        inventory[j] = inventory[j + 1];
    }
    (*count)--;
}

// Function to display the inventory
void display_inventory(struct product *inventory, int count) {
    // Print the header
    printf("Inventory: %d products\n", count);

    // Print the products
    for (int i = 0; i < count; i++) {
        printf("%d. %s (%d units, %.2f per unit)\n", i + 1, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Function to calculate the total cost of the inventory
float calculate_cost(struct product *inventory, int count) {
    float total_cost = 0;
    for (int i = 0; i < count; i++) {
        total_cost += inventory[i].quantity * inventory[i].price;
    }
    return total_cost;
}

int main() {
    // Create an inventory of 10 products
    struct product inventory[10];
    int count = 0;

    // Add some products to the inventory
    add_product(&inventory, &count, "Apples", 100, 0.50);
    add_product(&inventory, &count, "Oranges", 50, 0.25);
    add_product(&inventory, &count, "Bananas", 150, 0.30);
    add_product(&inventory, &count, "Chocolates", 200, 1.50);
    add_product(&inventory, &count, "Coffee", 100, 3.00);
    add_product(&inventory, &count, "Milk", 50, 2.50);
    add_product(&inventory, &count, "Bread", 200, 1.00);
    add_product(&inventory, &count, "Pasta", 100, 0.75);
    add_product(&inventory, &count, "Olive oil", 100, 10.00);
    add_product(&inventory, &count, "Beer", 50, 5.00);

    // Display the inventory
    display_inventory(inventory, count);

    // Remove a product from the inventory
    remove_product(&inventory, &count, "Chocolates");

    // Display the updated inventory
    display_inventory(inventory, count);

    // Calculate the total cost of the inventory
    float total_cost = calculate_cost(inventory, count);
    printf("Total cost: %.2f\n", total_cost);

    return 0;
}