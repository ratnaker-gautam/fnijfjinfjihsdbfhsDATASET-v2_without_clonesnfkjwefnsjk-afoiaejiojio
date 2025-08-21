//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[20];
    char type[20];
    int quantity;
    int price;
} Item;

Item inventory[100];
int inventorySize = 0;

void addItem(char *name, char *type, int quantity, int price) {
    strcpy(inventory[inventorySize].name, name);
    strcpy(inventory[inventorySize].type, type);
    inventory[inventorySize].quantity = quantity;
    inventory[inventorySize].price = price;
    inventorySize++;
}

void removeItem(char *name) {
    int i;
    for (i = 0; i < inventorySize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i] = inventory[inventorySize - 1];
            inventorySize--;
            return;
        }
    }
}

void updateItem(char *name, int quantity, int price) {
    int i;
    for (i = 0; i < inventorySize; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].quantity = quantity;
            inventory[i].price = price;
            return;
        }
    }
}

void printInventory() {
    int i;
    for (i = 0; i < inventorySize; i++) {
        printf("%s %s %d %d\n", inventory[i].name, inventory[i].type, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    addItem("Medkit", "Medical", 10, 20);
    addItem("Stimpak", "Medical", 20, 10);
    addItem("RadAway", "Medical", 15, 25);
    addItem("Ammo", "Ammunition", 50, 10);
    addItem("Water", "Consumable", 20, 5);
    addItem("Food", "Consumable", 10, 10);
    addItem("Gas", "Fuel", 10, 20);
    addItem("Parts", "Scrap", 25, 5);

    printf("Inventory:\n");
    printInventory();

    removeItem("Ammo");
    updateItem("RadAway", 25, 30);

    printf("\nUpdated Inventory:\n");
    printInventory();

    return 0;
}