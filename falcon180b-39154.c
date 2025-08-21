//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 50
#define MAX_QUANTITY 1000

// Define the structure for an item in the inventory
typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
} Item;

// Define the inventory as an array of items
Item inventory[MAX_ITEMS];
int inventorySize = 0;

// Function to add an item to the inventory
void addItem(char* name, int quantity) {
    // Check if there is space in the inventory
    if (inventorySize == MAX_ITEMS) {
        printf("Error: Inventory is full.\n");
        return;
    }

    // Add the item to the inventory
    strcpy(inventory[inventorySize].name, name);
    inventory[inventorySize].quantity = quantity;
    inventorySize++;
}

// Function to remove an item from the inventory
void removeItem(char* name) {
    // Search for the item in the inventory
    int i;
    for (i = 0; i < inventorySize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Remove the item from the inventory
            inventorySize--;
            strcpy(inventory[i].name, "");
            inventory[i].quantity = 0;
            break;
        }
    }
}

// Function to update the quantity of an item in the inventory
void updateQuantity(char* name, int quantity) {
    // Search for the item in the inventory
    int i;
    for (i = 0; i < inventorySize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Update the quantity of the item
            inventory[i].quantity = quantity;
            break;
        }
    }
}

// Function to display the inventory
void displayInventory() {
    printf("Inventory:\n");
    printf("--------------------\n");
    printf("Item Name | Quantity\n");
    printf("--------------------\n");

    int i;
    for (i = 0; i < inventorySize; i++) {
        printf("%-20s | %d\n", inventory[i].name, inventory[i].quantity);
    }
}

// Main function
int main() {
    // Initialize the inventory
    inventorySize = 0;

    // Add some items to the inventory
    addItem("Sherlock Holmes' Pipe", 1);
    addItem("Watson's Medical Bag", 1);
    addItem("Irene Adler's Portrait", 1);

    // Display the inventory
    displayInventory();

    // Remove an item from the inventory
    removeItem("Sherlock Holmes' Pipe");

    // Display the inventory again
    displayInventory();

    // Update the quantity of an item
    updateQuantity("Watson's Medical Bag", 2);

    // Display the inventory again
    displayInventory();

    return 0;
}