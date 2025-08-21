//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: single-threaded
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
    Item *items;
    int item_count;
} Inventory;

// Function prototypes
void initialize_inventory(Inventory *inventory);
void add_item(Inventory *inventory, const char *name, int quantity, float price);
void display_inventory(const Inventory *inventory);
void free_inventory(Inventory *inventory);
void sort_inventory_by_price(Inventory *inventory);

int main() {
    Inventory inventory;
    initialize_inventory(&inventory);

    add_item(&inventory, "Apples", 50, 0.5);
    add_item(&inventory, "Bananas", 30, 0.25);
    add_item(&inventory, "Oranges", 20, 0.75);
    
    printf("Initial inventory:\n");
    display_inventory(&inventory);

    sort_inventory_by_price(&inventory);
    printf("\nSorted inventory by price:\n");
    display_inventory(&inventory);

    free_inventory(&inventory);
    return 0;
}

void initialize_inventory(Inventory *inventory) {
    inventory->items = malloc(MAX_ITEMS * sizeof(Item));
    if (inventory->items == NULL) {
        fprintf(stderr, "Error allocating memory for inventory.\n");
        exit(EXIT_FAILURE);
    }
    inventory->item_count = 0;
}

void add_item(Inventory *inventory, const char *name, int quantity, float price) {
    if (inventory->item_count < MAX_ITEMS) {
        strcpy(inventory->items[inventory->item_count].name, name);
        inventory->items[inventory->item_count].quantity = quantity;
        inventory->items[inventory->item_count].price = price;
        inventory->item_count++;
    } else {
        fprintf(stderr, "Inventory is full. Cannot add more items.\n");
    }
}

void display_inventory(const Inventory *inventory) {
    printf("%-20s %-10s %-10s\n", "Item Name", "Quantity", "Price");
    printf("----------------------------------------------------\n");
    for (int i = 0; i < inventory->item_count; i++) {
        printf("%-20s %-10d $%-9.2f\n", inventory->items[i].name, inventory->items[i].quantity, inventory->items[i].price);
    }
}

void sort_inventory_by_price(Inventory *inventory) {
    for (int i = 0; i < inventory->item_count - 1; i++) {
        for (int j = i + 1; j < inventory->item_count; j++) {
            if (inventory->items[i].price > inventory->items[j].price) {
                Item temp = inventory->items[i];
                inventory->items[i] = inventory->items[j];
                inventory->items[j] = temp;
            }
        }
    }
}

void free_inventory(Inventory *inventory) {
    free(inventory->items);
    inventory->items = NULL; // Avoid dangling pointer
    inventory->item_count = 0;
}