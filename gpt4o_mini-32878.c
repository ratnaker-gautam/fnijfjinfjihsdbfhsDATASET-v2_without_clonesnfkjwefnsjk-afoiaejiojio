//GPT-4o-mini DATASET v1.0 Category: Warehouse Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define ITEM_NAME_LENGTH 30

typedef struct {
    char name[ITEM_NAME_LENGTH];
    int quantity;
    int id;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int totalItems;
} Warehouse;

void initializeWarehouse(Warehouse *w) {
    w->totalItems = 0;
}

void restockItem(Warehouse *w, const char *name, int quantity) {
    if (w->totalItems >= MAX_ITEMS) {
        printf("Warehouse is full! Cannot add more items.\n");
        return;
    }

    for (int i = 0; i < w->totalItems; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].quantity += quantity;
            printf("Restocked %d of item '%s' (New Quantity: %d)\n", quantity, name, w->items[i].quantity);
            return;
        }
    }

    strncpy(w->items[w->totalItems].name, name, ITEM_NAME_LENGTH);
    w->items[w->totalItems].quantity = quantity;
    w->items[w->totalItems].id = w->totalItems;  // Assign a unique id
    w->totalItems++;
    printf("Added new item '%s' with quantity %d\n", name, quantity);
}

void displayItems(const Warehouse *w) {
    printf("Items in Warehouse:\n");
    for (int i = 0; i < w->totalItems; i++) {
        printf("ID: %d | Name: %s | Quantity: %d\n", w->items[i].id, w->items[i].name, w->items[i].quantity);
    }
}

void dispatchItem(Warehouse *w, int id, int amount) {
    if (id < 0 || id >= w->totalItems) {
        printf("Error: Item ID %d does not exist.\n", id);
        return;
    }
    if (amount > w->items[id].quantity) {
        printf("Error: Insufficient quantity for item '%s'. Available: %d, Requested: %d\n", w->items[id].name, w->items[id].quantity, amount);
        return;
    }

    w->items[id].quantity -= amount;
    printf("Dispatched %d of item '%s' (Remaining: %d)\n", amount, w->items[id].name, w->items[id].quantity);
}

void simulatePostApocalypticScenario(Warehouse *w) {
    printf("Simulating post-apocalyptic warehouse scenario...\n");

    restockItem(w, "Canned Beans", 50);
    restockItem(w, "Water Purifier", 20);
    restockItem(w, "Flashlight", 10);
    restockItem(w, "First Aid Kit", 5);
    
    displayItems(w);

    dispatchItem(w, 0, 10);    // Dispatching 10 Canned Beans
    dispatchItem(w, 1, 5);     // Dispatching 5 Water Purifiers
    dispatchItem(w, 2, 3);     // Dispatching 3 Flashlights
    
    displayItems(w);

    dispatchItem(w, 0, 45);    // Attempting to dispatch 45 Canned Beans
    dispatchItem(w, 4, 1);     // Attempting to dispatch non-existent item
    dispatchItem(w, 1, 20);    // Attempting to dispatch more Water Purifiers than available

    printf("Final status of warehouse:\n");
    displayItems(w);
}

int main() {
    Warehouse myWarehouse;
    initializeWarehouse(&myWarehouse);
    simulatePostApocalypticScenario(&myWarehouse);
    return 0;
}