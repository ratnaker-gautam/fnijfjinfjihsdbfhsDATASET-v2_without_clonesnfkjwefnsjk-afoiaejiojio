//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the inventory
#define MAX_ITEMS 100

// Define the structure of an item in the inventory
typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

// Declare the inventory array
Item inventory[MAX_ITEMS];

// Declare the number of items in the inventory
int numItems = 0;

// Function to add an item to the inventory
void addItem(Item item) {
    // Check if the inventory is full
    if (numItems == MAX_ITEMS) {
        printf("Error: The inventory is full.\n");
        return;
    }

    // Add the item to the inventory
    inventory[numItems] = item;
    numItems++;
}

// Function to remove an item from the inventory
void removeItem(char *name) {
    // Find the item in the inventory
    int index = -1;
    for (int i = 0; i < numItems; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the item was found
    if (index == -1) {
        printf("Error: The item was not found in the inventory.\n");
        return;
    }

    // Remove the item from the inventory
    for (int i = index; i < numItems - 1; i++) {
        inventory[i] = inventory[i + 1];
    }
    numItems--;
}

// Function to update the quantity of an item in the inventory
void updateQuantity(char *name, int quantity) {
    // Find the item in the inventory
    int index = -1;
    for (int i = 0; i < numItems; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the item was found
    if (index == -1) {
        printf("Error: The item was not found in the inventory.\n");
        return;
    }

    // Update the quantity of the item
    inventory[index].quantity = quantity;
}

// Function to print the inventory
void printInventory() {
    printf("Inventory:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s %d %f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Main function
int main() {
    // Add some items to the inventory
    Item item1 = {"Aspirin", 100, 0.50};
    addItem(item1);
    Item item2 = {"Ibuprofen", 50, 0.75};
    addItem(item2);
    Item item3 = {"Acetaminophen", 25, 1.00};
    addItem(item3);

    // Print the inventory
    printInventory();

    // Remove an item from the inventory
    removeItem("Ibuprofen");

    // Update the quantity of an item in the inventory
    updateQuantity("Aspirin", 75);

    // Print the inventory again
    printInventory();

    return 0;
}