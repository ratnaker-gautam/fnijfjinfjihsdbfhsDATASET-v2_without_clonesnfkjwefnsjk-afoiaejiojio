//GPT-4o-mini DATASET v1.0 Category: Error handling ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct {
    int id;
    char name[50];
    float price;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int count;
} Inventory;

void initializeInventory(Inventory *inventory) {
    inventory->count = 0;
}

void handleError(const char *message) {
    fprintf(stderr, "Error: %s\n", message);
    exit(EXIT_FAILURE);
}

void addItem(Inventory *inventory, int id, const char *name, float price) {
    if (inventory->count >= MAX_ITEMS) {
        handleError("Inventory is full, cannot add more items!");
    }
    
    inventory->items[inventory->count].id = id;
    snprintf(inventory->items[inventory->count].name, sizeof(inventory->items[inventory->count].name), "%s", name);
    inventory->items[inventory->count].price = price;
    inventory->count++;
}

void listItems(const Inventory *inventory) {
    if (inventory->count == 0) {
        printf("Inventory is empty.\n");
        return;
    }
    
    printf("\nCurrent Inventory Items:\n");
    for (int i = 0; i < inventory->count; i++) {
        printf("ID: %d, Name: %s, Price: $%.2f\n", inventory->items[i].id, inventory->items[i].name, inventory->items[i].price);
    }
}

void removeItem(Inventory *inventory, int id) {
    int found = 0;
    for (int i = 0; i < inventory->count; i++) {
        if (inventory->items[i].id == id) {
            found = 1;
            for (int j = i; j < inventory->count - 1; j++) {
                inventory->items[j] = inventory->items[j + 1];
            }
            inventory->count--;
            printf("Item with ID %d has been removed.\n", id);
            break;
        }
    }
    
    if (!found) {
        handleError("Item not found, unable to remove!");
    }
}

void findItemById(const Inventory *inventory, int id) {
    for (int i = 0; i < inventory->count; i++) {
        if (inventory->items[i].id == id) {
            printf("Item found: ID: %d, Name: %s, Price: $%.2f\n", inventory->items[i].id, inventory->items[i].name, inventory->items[i].price);
            return;
        }
    }
    handleError("Item not found in inventory!");
}

int main() {
    Inventory inventory;
    initializeInventory(&inventory);
    
    addItem(&inventory, 1, "Apple", 0.99);
    addItem(&inventory, 2, "Banana", 0.59);
    addItem(&inventory, 3, "Orange", 0.79);
    
    listItems(&inventory);
    
    findItemById(&inventory, 2);
    
    removeItem(&inventory, 3);
    
    listItems(&inventory);
    
    // Testing for handling errors
    // Uncommenting below line will trigger an error for full inventory
    // for (int i = 4; i < 105; i++) {
    //     addItem(&inventory, i, "Item", (float)i);
    // }
    
    // Uncommenting below line will trigger an error for item not found
    // removeItem(&inventory, 10);
    
    return 0;
}