//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be stored in the inventory
#define MAX_ITEMS 100

// Define the structure of an item in the inventory
typedef struct item {
    char name[50];
    int quantity;
    float price;
} item;

// Declare the array of items in the inventory
item inventory[MAX_ITEMS];

// Function to add an item to the inventory
void add_item(char *name, int quantity, float price) {
    // Find the first empty slot in the inventory
    int i = 0;
    while (inventory[i].name[0] != '\0' && i < MAX_ITEMS) {
        i++;
    }

    // If there is no empty slot, print an error message and return
    if (i == MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Copy the item's details into the inventory
    strcpy(inventory[i].name, name);
    inventory[i].quantity = quantity;
    inventory[i].price = price;

    // Print a success message
    printf("Item added to inventory.\n");
}

// Function to remove an item from the inventory
void remove_item(char *name) {
    // Find the item in the inventory
    int i = 0;
    while (strcmp(inventory[i].name, name) != 0 && i < MAX_ITEMS) {
        i++;
    }

    // If the item is not found, print an error message and return
    if (i == MAX_ITEMS) {
        printf("Error: Item not found in inventory.\n");
        return;
    }

    // Shift the items after the removed item to the left
    for (int j = i; j < MAX_ITEMS - 1; j++) {
        strcpy(inventory[j].name, inventory[j + 1].name);
        inventory[j].quantity = inventory[j + 1].quantity;
        inventory[j].price = inventory[j + 1].price;
    }

    // Clear the last item in the inventory
    inventory[MAX_ITEMS - 1].name[0] = '\0';
    inventory[MAX_ITEMS - 1].quantity = 0;
    inventory[MAX_ITEMS - 1].price = 0.0;

    // Print a success message
    printf("Item removed from inventory.\n");
}

// Function to update the quantity of an item in the inventory
void update_quantity(char *name, int quantity) {
    // Find the item in the inventory
    int i = 0;
    while (strcmp(inventory[i].name, name) != 0 && i < MAX_ITEMS) {
        i++;
    }

    // If the item is not found, print an error message and return
    if (i == MAX_ITEMS) {
        printf("Error: Item not found in inventory.\n");
        return;
    }

    // Update the quantity of the item
    inventory[i].quantity = quantity;

    // Print a success message
    printf("Item quantity updated.\n");
}

// Function to print the inventory
void print_inventory() {
    // Print the header of the table
    printf("%-5s %-20s %-10s %-10s\n", "ID", "Name", "Quantity", "Price");

    // Print the items in the inventory
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (inventory[i].name[0] != '\0') {
            printf("%-5d %-20s %-10d %-10.2f\n", i + 1, inventory[i].name, inventory[i].quantity, inventory[i].price);
        }
    }
}

// Main function
int main() {
    // Add some items to the inventory
    add_item("Paracetamol", 100, 10.0);
    add_item("Ibuprofen", 50, 15.0);
    add_item("Aspirin", 25, 5.0);

    // Print the inventory
    print_inventory();

    // Remove an item from the inventory
    remove_item("Aspirin");

    // Update the quantity of an item in the inventory
    update_quantity("Paracetamol", 75);

    // Print the inventory again
    print_inventory();

    return 0;
}