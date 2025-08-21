//Falcon-180B DATASET v1.0 Category: Product Inventory System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

// Define the structure for each item in the inventory
typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    double price;
} Item;

// Function to add a new item to the inventory
void addItem(Item* inventory, int numItems, char* name, int quantity, double price) {
    if (numItems >= MAX_ITEMS) {
        printf("Inventory is full.\n");
        return;
    }

    strcpy(inventory[numItems].name, name);
    inventory[numItems].quantity = quantity;
    inventory[numItems].price = price;

    printf("Item added to inventory.\n");
    numItems++;
}

// Function to display the current inventory
void displayInventory(Item* inventory, int numItems) {
    printf("Inventory:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%d. %s - %d in stock - $%.2f each\n", i+1, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

// Function to update the quantity of an item in the inventory
void updateQuantity(Item* inventory, int numItems, char* name, int quantity) {
    int found = 0;
    for (int i = 0; i < numItems; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = quantity;
            found = 1;
            break;
        }
    }

    if (!found) {
        printf("Item not found in inventory.\n");
    }
}

// Function to calculate the total value of the inventory
double calculateTotalValue(Item* inventory, int numItems) {
    double totalValue = 0;
    for (int i = 0; i < numItems; i++) {
        totalValue += inventory[i].quantity * inventory[i].price;
    }
    return totalValue;
}

int main() {
    Item inventory[MAX_ITEMS];
    int numItems = 0;

    // Add some items to the inventory
    addItem(inventory, numItems, "Widget", 100, 5.99);
    addItem(inventory, numItems, "Gizmo", 50, 9.99);

    // Display the inventory
    displayInventory(inventory, numItems);

    // Update the quantity of an item
    updateQuantity(inventory, numItems, "Widget", 75);

    // Display the updated inventory
    displayInventory(inventory, numItems);

    // Calculate the total value of the inventory
    double totalValue = calculateTotalValue(inventory, numItems);
    printf("Total value of inventory: $%.2f\n", totalValue);

    return 0;
}