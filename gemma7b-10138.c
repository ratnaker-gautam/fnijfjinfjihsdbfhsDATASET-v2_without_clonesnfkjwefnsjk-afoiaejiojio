//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: multiplayer
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void displayInventory() {
    printf("Inventory:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d units, $%.2f per unit\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void updateQuantity(char *itemName, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, itemName) == 0) {
            items[i].quantity = quantity;
            break;
        }
    }
}

void addItem(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            break;
        }
    }
}

int main() {
    // Initialize the inventory
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].quantity = 0;
    }

    // Add items to the inventory
    addItem("Apple", 10, 1.20);
    addItem("Banana", 5, 0.80);
    addItem("Orange", 7, 0.90);

    // Display the inventory
    displayInventory();

    // Update the quantity of Apple
    updateQuantity("Apple", 15);

    // Display the updated inventory
    displayInventory();

    return 0;
}