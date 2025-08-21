//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>

// Define a structure to represent an item in the inventory
struct Item {
    char name[100];
    int quantity;
};

// Define a function to add an item to the inventory
void addItem(struct Item *inventory, char *name, int quantity) {
    // Check if the inventory is full
    if (inventory[quantity].quantity == 100) {
        printf("Inventory is full, cannot add item %s\n", name);
        return;
    }

    // Create a new item
    struct Item newItem;
    strcpy(newItem.name, name);
    newItem.quantity = quantity;

    // Add the new item to the inventory
    inventory[quantity] = newItem;

    // Print a message to the user
    printf("Item %s added to inventory with quantity %d\n", name, quantity);
}

// Define a function to remove an item from the inventory
void removeItem(struct Item *inventory, char *name) {
    // Find the item in the inventory
    int index = -1;
    for (int i = 0; i < 100; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // If the item is not in the inventory, print an error message
    if (index == -1) {
        printf("Item %s not found in inventory\n", name);
        return;
    }

    // Remove the item from the inventory
    inventory[index] = inventory[index + 1];
    inventory[index + 1].quantity = 0;

    // Print a message to the user
    printf("Item %s removed from inventory with quantity %d\n", name, inventory[index].quantity);
}

// Define a function to display the inventory
void displayInventory(struct Item *inventory) {
    // Print the inventory name
    printf("Inventory: %s\n", inventory[0].name);

    // Print the inventory items
    for (int i = 0; i < 100; i++) {
        printf("%d. Item: %s, Quantity: %d\n", i+1, inventory[i].name, inventory[i].quantity);
    }
}

int main() {
    struct Item inventory[100];

    // Add items to the inventory
    addItem(inventory, "Chair", 10);
    addItem(inventory, "Table", 5);
    addItem(inventory, "Desk", 3);
    addItem(inventory, "Sofa", 2);

    // Display the inventory
    displayInventory(inventory);

    // Remove items from the inventory
    removeItem(inventory, "Chair");
    removeItem(inventory, "Desk");

    // Display the updated inventory
    displayInventory(inventory);

    return 0;
}