//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: Cyberpunk
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 50
#define WAREHOUSE_NAME_LENGTH 50

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int quantity;
    float weight;
} Item;

typedef struct {
    char name[WAREHOUSE_NAME_LENGTH];
    Item items[MAX_ITEMS];
    int itemCount;
} Warehouse;

Warehouse createWarehouse(const char* name) {
    Warehouse warehouse;
    strncpy(warehouse.name, name, WAREHOUSE_NAME_LENGTH);
    warehouse.itemCount = 0;
    return warehouse;
}

void addItem(Warehouse* warehouse, const char* name, int quantity, float weight) {
    if (warehouse->itemCount >= MAX_ITEMS) {
        printf("Warehouse full, cannot add more items.\n");
        return;
    }
    Item newItem;
    strncpy(newItem.name, name, ITEM_NAME_LENGTH);
    newItem.quantity = quantity;
    newItem.weight = weight;
    warehouse->items[warehouse->itemCount++] = newItem;
    printf("Added %d of '%s' to warehouse '%s'\n", quantity, name, warehouse->name);
}

void removeItem(Warehouse* warehouse, const char* name, int quantity) {
    for (int i = 0; i < warehouse->itemCount; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            if (warehouse->items[i].quantity < quantity) {
                printf("Not enough quantity of '%s' to remove. Current quantity: %d\n", name, warehouse->items[i].quantity);
                return;
            }
            warehouse->items[i].quantity -= quantity;
            printf("Removed %d of '%s' from warehouse '%s'\n", quantity, name, warehouse->name);
            if (warehouse->items[i].quantity == 0) {
                warehouse->items[i] = warehouse->items[warehouse->itemCount - 1];
                warehouse->itemCount--;
            }
            return;
        }
    }
    printf("Item '%s' not found in warehouse '%s'\n", name, warehouse->name);
}

void listItems(const Warehouse* warehouse) {
    printf("Listing all items in warehouse '%s':\n", warehouse->name);
    for (int i = 0; i < warehouse->itemCount; i++) {
        printf(" - %s: %d units (%.2f kg each)\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].weight);
    }
}

void simulateCyberpunkWarehouse() {
    srand(time(NULL));
    Warehouse warehouse = createWarehouse("Neon Alley Depot");

    // Add some random items to the warehouse
    addItem(&warehouse, "Holo Gun", rand() % 10 + 1, 2.5);
    addItem(&warehouse, "Cybernetic Arm", rand() % 5 + 1, 8.5);
    addItem(&warehouse, "Nano Med Kit", rand() % 15 + 1, 0.5);
    addItem(&warehouse, "VR Headset", rand() % 20 + 1, 0.7);
    addItem(&warehouse, "Neural Interface", rand() % 3 + 1, 1.2);

    // List current items
    listItems(&warehouse);

    // Remove an item dynamically
    removeItem(&warehouse, "Nano Med Kit", rand() % 5 + 1);
    listItems(&warehouse);

    // Attempt to remove a nonexistent item
    removeItem(&warehouse, "Quantum Chip", 1);

    // Cycle through items and remove some
    for (int i = 0; i < 2; i++) {
        if (warehouse.itemCount == 0) {
            break;
        }
        int index = rand() % warehouse.itemCount;
        int quantityToRemove = rand() % (warehouse.items[index].quantity + 1);
        removeItem(&warehouse, warehouse.items[index].name, quantityToRemove);
    }

    // Final list of items
    listItems(&warehouse);
}

int main() {
    printf("Welcome to Neon Alley Depot - Your Cyberpunk Warehouse Management System!\n");
    simulateCyberpunkWarehouse();
    return 0;
}