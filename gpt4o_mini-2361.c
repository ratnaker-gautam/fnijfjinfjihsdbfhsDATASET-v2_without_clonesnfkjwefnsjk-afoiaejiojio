//GPT-4o-mini DATASET v1.0 Category: Data structures visualization ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#include <time.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 20
#define MAX_ITEM_NAME_LENGTH 30

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int id;
    int quantity;
} CyberItem;

typedef struct {
    CyberItem items[MAX_ITEMS];
    int itemCount;
} CyberInventory;

void initInventory(CyberInventory *inventory) {
    inventory->itemCount = 0;
}

void addItem(CyberInventory *inventory, const char *name, int id, int quantity) {
    if (inventory->itemCount >= MAX_ITEMS) {
        printf("Inventory full! Cannot add more items.\n");
        return;
    }
    strncpy(inventory->items[inventory->itemCount].name, name, MAX_ITEM_NAME_LENGTH);
    inventory->items[inventory->itemCount].id = id;
    inventory->items[inventory->itemCount].quantity = quantity;
    inventory->itemCount++;
}

void removeItem(CyberInventory *inventory, int id) {
    for (int i = 0; i < inventory->itemCount; i++) {
        if (inventory->items[i].id == id) {
            for (int j = i; j < inventory->itemCount - 1; j++) {
                inventory->items[j] = inventory->items[j + 1];
            }
            inventory->itemCount--;
            printf("Removed item id %d from inventory.\n", id);
            return;
        }
    }
    printf("Item id %d not found in inventory.\n", id);
}

void displayInventory(const CyberInventory *inventory) {
    printf("\n--- Cyber Inventory ---\n");
    for (int i = 0; i < inventory->itemCount; i++) {
        printf("ID: %d | Name: %s | Quantity: %d\n",
               inventory->items[i].id, inventory->items[i].name, inventory->items[i].quantity);
    }
    printf("-----------------------\n");
}

int randomDelay(int max) {
    usleep(rand() % max * 1000);  // Random delay in milliseconds
}

void simulateInventoryManagement() {
    CyberInventory inventory;
    char *itemNames[] = {"Neon Blade", "Holo-Projector", "Cybernetic Enhancer", "Nanobot Colony", "Augmentation Armor"};
    int itemId = 1;

    initInventory(&inventory);
    srand(time(NULL));  // Seed for randomness

    for (int i = 0; i < 5; i++) {
        int quantity = rand() % 10 + 1;  // Random quantity between 1 and 10
        addItem(&inventory, itemNames[i], itemId++, quantity);
        displayInventory(&inventory);
        randomDelay(500);
    }

    for (int i = 1; i <= 5; i++) {
        removeItem(&inventory, i);
        displayInventory(&inventory);
        randomDelay(500);
    }

    printf("Final Inventory:\n");
    displayInventory(&inventory);
}

int main() {
    printf("Welcome to the Cyberpunk Inventory Manager!\n>");
    simulateInventoryManagement();
    printf("Exiting...\n");
    return 0;
}