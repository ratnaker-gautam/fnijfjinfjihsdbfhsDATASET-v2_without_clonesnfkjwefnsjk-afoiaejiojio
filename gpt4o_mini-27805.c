//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    int quantity;
    float price;
} BakeryItem;

typedef struct {
    BakeryItem *items;
    int size;
    int capacity;
} Inventory;

// Function prototypes
Inventory* createInventory(int initialCapacity);
void addItem(Inventory *inventory, const char *name, int quantity, float price);
void displayInventory(const Inventory *inventory);
void deleteItem(Inventory *inventory, const char *name);
void freeInventory(Inventory *inventory);

int main() {
    Inventory *bakeryInventory = createInventory(2);
    
    addItem(bakeryInventory, "Croissant", 10, 1.50);
    addItem(bakeryInventory, "Baguette", 5, 2.00);
    addItem(bakeryInventory, "Brownie", 8, 1.20);
    
    printf("Current Inventory:\n");
    displayInventory(bakeryInventory);
    
    printf("\nDeleting Baguette...\n");
    deleteItem(bakeryInventory, "Baguette");
    
    printf("Updated Inventory:\n");
    displayInventory(bakeryInventory);
    
    freeInventory(bakeryInventory);
    return 0;
}

Inventory* createInventory(int initialCapacity) {
    Inventory *inventory = (Inventory *)malloc(sizeof(Inventory));
    if (!inventory) {
        fprintf(stderr, "Memory allocation failed for inventory\n");
        exit(EXIT_FAILURE);
    }
    inventory->size = 0;
    inventory->capacity = initialCapacity;
    inventory->items = (BakeryItem *)malloc(sizeof(BakeryItem) * initialCapacity);
    if (!inventory->items) {
        fprintf(stderr, "Memory allocation failed for items\n");
        free(inventory);
        exit(EXIT_FAILURE);
    }
    return inventory;
}

void addItem(Inventory *inventory, const char *name, int quantity, float price) {
    if (inventory->size == inventory->capacity) {
        inventory->capacity *= 2;
        inventory->items = (BakeryItem *)realloc(inventory->items, sizeof(BakeryItem) * inventory->capacity);
        if (!inventory->items) {
            fprintf(stderr, "Memory reallocation failed while adding item\n");
            exit(EXIT_FAILURE);
        }
    }
    strncpy(inventory->items[inventory->size].name, name, MAX_NAME_LENGTH);
    inventory->items[inventory->size].quantity = quantity;
    inventory->items[inventory->size].price = price;
    inventory->size++;
}

void displayInventory(const Inventory *inventory) {
    for (int i = 0; i < inventory->size; i++) {
        printf("Item: %s, Quantity: %d, Price: $%.2f\n",
               inventory->items[i].name,
               inventory->items[i].quantity,
               inventory->items[i].price);
    }
}

void deleteItem(Inventory *inventory, const char *name) {
    for (int i = 0; i < inventory->size; i++) {
        if (strcmp(inventory->items[i].name, name) == 0) {
            for (int j = i; j < inventory->size - 1; j++) {
                inventory->items[j] = inventory->items[j + 1];
            }
            inventory->size--;
            return;
        }
    }
    printf("Item '%s' not found in inventory.\n", name);
}

void freeInventory(Inventory *inventory) {
    free(inventory->items);
    free(inventory);
}