//MISTRAL-7B DATASET v1.0 Category: Product Inventory System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_INVENTORY 50

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} InventoryItem;

InventoryItem inventory[MAX_INVENTORY];
int inventoryCount = 0;

void addItem(int id, const char* name, int qty, float price) {
    if (inventoryCount >= MAX_INVENTORY) {
        printf("Inventory is full.\n");
        return;
    }

    inventory[inventoryCount].id = id;
    strcpy(inventory[inventoryCount].name, name);
    inventory[inventoryCount].quantity = qty;
    inventory[inventoryCount].price = price;

    inventoryCount++;
}

void removeItem(int id) {
    int i;

    for (i = 0; i < inventoryCount; i++) {
        if (inventory[i].id == id) {
            memmove(&inventory[i], &inventory[i + 1], sizeof(InventoryItem) * (inventoryCount - i - 1));
            inventoryCount--;
            break;
        }
    }
}

void displayInventory() {
    int i;

    printf("\nCurrent Inventory:\n");
    for (i = 0; i < inventoryCount; i++) {
        printf("%d. %s (Quantity: %d, Price: %.2f)\n", i + 1, inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    addItem(1, "Apple", 10, 0.5);
    addItem(2, "Banana", 15, 0.3);
    addItem(3, "Orange", 7, 0.7);

    displayInventory();

    removeItem(1);

    displayInventory();

    return 0;
}