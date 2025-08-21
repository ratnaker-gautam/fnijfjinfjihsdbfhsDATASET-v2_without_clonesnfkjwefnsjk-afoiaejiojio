//Falcon-180B DATASET v1.0 Category: System administration ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items that can be stored in the inventory
#define MAX_ITEMS 100

// Define the structure of an item in the inventory
typedef struct {
    char name[50];
    int quantity;
    int value;
} Item;

// Declare the global inventory array
Item inventory[MAX_ITEMS];

// Declare the number of items currently in the inventory
int numItems = 0;

// Function to add an item to the inventory
void addItem(char* name, int quantity, int value) {
    // Check if there is space in the inventory
    if (numItems >= MAX_ITEMS) {
        printf("Inventory is full! Cannot add %s.\n", name);
        return;
    }

    // Add the item to the inventory
    strcpy(inventory[numItems].name, name);
    inventory[numItems].quantity = quantity;
    inventory[numItems].value = value;
    numItems++;

    printf("%s added to the inventory.\n", name);
}

// Function to remove an item from the inventory
void removeItem(char* name) {
    // Search for the item in the inventory
    int i;
    for (i = 0; i < numItems; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            // Remove the item from the inventory
            numItems--;
            if (i < numItems) {
                memcpy(&inventory[i], &inventory[i+1], sizeof(Item));
            }
            printf("%s removed from the inventory.\n", name);
            return;
        }
    }

    // Item not found in the inventory
    printf("%s not found in the inventory.\n", name);
}

// Function to display the current contents of the inventory
void displayInventory() {
    int i;
    for (i = 0; i < numItems; i++) {
        printf("%-20s %4d %6d gold coins\n", inventory[i].name, inventory[i].quantity, inventory[i].value);
    }
}

// Main function
int main() {
    // Initialize the inventory
    numItems = 0;
    memset(inventory, 0, sizeof(inventory));

    // Add some items to the inventory
    addItem("Sword", 1, 50);
    addItem("Shield", 1, 30);
    addItem("Armor", 1, 100);

    // Display the inventory
    printf("\nCurrent inventory:\n");
    displayInventory();

    // Remove an item from the inventory
    removeItem("Sword");

    // Display the updated inventory
    printf("\nInventory after removing Sword:\n");
    displayInventory();

    return 0;
}