//GPT-4o-mini DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define NAME_LEN 30

typedef struct {
    char name[NAME_LEN];
    int quantity;
    int condition; // Representing how 'usable' the item is from 0 (broken) to 100 (perfect)
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Inventory;

void initInventory(Inventory *inventory) {
    inventory->count = 0;
}

void addItem(Inventory *inventory, const char *name, int quantity, int condition) {
    if (inventory->count < MAX_ITEMS) {
        strncpy(inventory->items[inventory->count].name, name, NAME_LEN);
        inventory->items[inventory->count].quantity = quantity;
        inventory->items[inventory->count].condition = condition;
        inventory->count++;
    } else {
        printf("Inventory full! Cannot add more items.\n");
    }
}

void displayInventory(const Inventory *inventory) {
    printf("\n--- Inventory ---\n");
    for (int i = 0; i < inventory->count; i++) {
        printf("Item: %s | Quantity: %d | Condition: %d%%\n", 
                inventory->items[i].name, 
                inventory->items[i].quantity, 
                inventory->items[i].condition);
    }
    printf("------------------\n");
}

void removeItem(Inventory *inventory, const char *name) {
    for (int i = 0; i < inventory->count; i++) {
        if (strcmp(inventory->items[i].name, name) == 0) {
            // Shift items left
            for (int j = i; j < inventory->count - 1; j++) {
                inventory->items[j] = inventory->items[j + 1];
            }
            inventory->count--;
            printf("Removed item: %s from inventory.\n", name);
            return;
        }
    }
    printf("Item %s not found in inventory!\n", name);
}

void modifyCondition(Inventory *inventory, const char *name, int newCondition) {
    for (int i = 0; i < inventory->count; i++) {
        if (strcmp(inventory->items[i].name, name) == 0) {
            inventory->items[i].condition = newCondition;
            printf("Updated condition of item %s to %d%%.\n", name, newCondition);
            return;
        }
    }
    printf("Item %s not found in inventory!\n", name);
}

int main() {
    Inventory inventory;
    initInventory(&inventory);

    // Adding some items
    addItem(&inventory, "Canned Beans", 5, 90);
    addItem(&inventory, "Rusty Knife", 1, 50);
    addItem(&inventory, "Water Bottle", 3, 80);
    addItem(&inventory, "First Aid Kit", 2, 100);
    
    displayInventory(&inventory);
    
    // Modifying condition
    modifyCondition(&inventory, "Rusty Knife", 30);
    displayInventory(&inventory);

    // Removing an item
    removeItem(&inventory, "Canned Beans");
    displayInventory(&inventory);

    // Trying to remove an item that's not in the inventory
    removeItem(&inventory, "Nonexistent Item");

    return 0;
}