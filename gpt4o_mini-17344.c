//GPT-4o-mini DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int itemCount;
} Inventory;

void initInventory(Inventory *inventory) {
    inventory->itemCount = 0;
}

void addItem(Inventory *inventory, char *name, int quantity, float price) {
    if (inventory->itemCount < MAX_ITEMS) {
        strcpy(inventory->items[inventory->itemCount].name, name);
        inventory->items[inventory->itemCount].quantity = quantity;
        inventory->items[inventory->itemCount].price = price;
        inventory->itemCount++;
        printf("Added %s (x%d) to the inventory.\n", name, quantity);
    } else {
        printf("Inventory full! Cannot add new item: %s\n", name);
    }
}

void displayInventory(const Inventory *inventory) {
    printf("\n--- Inventory ---\n");
    for (int i = 0; i < inventory->itemCount; i++) {
        printf("%s: %d units left, Price per unit: %.2f\n", 
            inventory->items[i].name, 
            inventory->items[i].quantity, 
            inventory->items[i].price);
    }
    printf("------------------\n");
}

void updateItem(Inventory *inventory, char *name, int quantity) {
    for (int i = 0; i < inventory->itemCount; i++) {
        if (strcmp(inventory->items[i].name, name) == 0) {
            inventory->items[i].quantity += quantity;
            printf("Updated %s by %d units. New quantity: %d.\n", name, quantity, inventory->items[i].quantity);
            return;
        }
    }
    printf("Item %s not found in inventory.\n", name);
}

void removeItem(Inventory *inventory, char *name) {
    for (int i = 0; i < inventory->itemCount; i++) {
        if (strcmp(inventory->items[i].name, name) == 0) {
            for (int j = i; j < inventory->itemCount - 1; j++) {
                inventory->items[j] = inventory->items[j + 1];
            }
            inventory->itemCount--;
            printf("Removed %s from the inventory.\n", name);
            return;
        }
    }
    printf("Item %s not found, cannot remove.\n", name);
}

void searchItem(const Inventory *inventory, char *name) {
    for (int i = 0; i < inventory->itemCount; i++) {
        if (strcmp(inventory->items[i].name, name) == 0) {
            printf("Found %s: %d units left, Price per unit: %.2f\n", 
                name, 
                inventory->items[i].quantity, 
                inventory->items[i].price);
            return;
        }
    }
    printf("Item %s not found in inventory.\n", name);
}

void createSampleInventory(Inventory *inventory) {
    addItem(inventory, "Canned Beans", 10, 1.5);
    addItem(inventory, "Bottled Water", 20, 0.8);
    addItem(inventory, "Rusty Tools", 5, 5.0);
    addItem(inventory, "Dried Meat", 8, 7.2);
    addItem(inventory, "Scrap Metal", 50, 0.2);
}

int main() {
    Inventory myInventory;
    initInventory(&myInventory);
    createSampleInventory(&myInventory);

    displayInventory(&myInventory);

    updateItem(&myInventory, "Canned Beans", 5);
    searchItem(&myInventory, "Bottled Water");
    removeItem(&myInventory, "Scrap Metal");
    
    displayInventory(&myInventory);

    return 0;
}