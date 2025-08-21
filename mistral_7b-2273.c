//MISTRAL-7B DATASET v1.0 Category: Warehouse Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int stock;
} Item;

Item inventory[MAX_ITEMS];

void initializeInventory() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(inventory[i].name, "Unknown");
        inventory[i].stock = 0;
    }
}

void addItem(char *name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            inventory[i].stock += quantity;
            return;
        }
    }

    strcpy(inventory[MAX_ITEMS - 1].name, name);
    inventory[MAX_ITEMS - 1].stock = quantity;
}

void removeItem(char *name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            if (inventory[i].stock < quantity) {
                printf("Error: Not enough stock.\n");
                return;
            }

            inventory[i].stock -= quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void displayInventory() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strlen(inventory[i].name) > 0) {
            printf("%s: %d\n", inventory[i].name, inventory[i].stock);
        }
    }
}

int main() {
    initializeInventory();

    addItem("Apple", 10);
    addItem("Banana", 5);
    addItem("Orange", 7);

    displayInventory();

    removeItem("Banana", 3);

    displayInventory();

    return 0;
}