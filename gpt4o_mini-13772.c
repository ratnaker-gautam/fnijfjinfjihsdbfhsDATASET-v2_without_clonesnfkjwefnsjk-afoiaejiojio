//GPT-4o-mini DATASET v1.0 Category: Memory management ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define NAME_SIZE 50
#define MAX_ITEMS 100

typedef struct {
    char name[NAME_SIZE];
    int quantity;
} Item;

Item* inventory[MAX_ITEMS];
int item_count = 0;

void add_item(const char* name, int quantity) {
    // Check if inventory can hold more items
    if(item_count >= MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }
    
    // Allocate memory for the new item
    Item* new_item = (Item*)malloc(sizeof(Item));
    if(new_item == NULL) {
        printf("Memory allocation failed!\n");
        return;
    }

    // Set item properties
    strncpy(new_item->name, name, NAME_SIZE - 1);
    new_item->name[NAME_SIZE - 1] = '\0'; // Ensure null-termination
    new_item->quantity = quantity;

    // Add item to inventory
    inventory[item_count++] = new_item;
    printf("Added item: %s (Quantity: %d)\n", new_item->name, new_item->quantity);
}

void remove_item(const char* name) {
    for(int i = 0; i < item_count; i++) {
        if(strcmp(inventory[i]->name, name) == 0) {
            // Reclaim memory
            free(inventory[i]);

            // Shift items to fill the gap
            for(int j = i; j < item_count - 1; j++) {
                inventory[j] = inventory[j + 1];
            }
            item_count--;
            printf("Removed item: %s\n", name);
            return;
        }
    }
    printf("Item not found: %s\n", name);
}

void display_inventory() {
    if(item_count == 0) {
        printf("Inventory is empty!\n");
        return;
    }

    printf("Current Inventory:\n");
    for(int i = 0; i < item_count; i++) {
        printf("Item: %s, Quantity: %d\n", inventory[i]->name, inventory[i]->quantity);
    }
}

void free_inventory() {
    for(int i = 0; i < item_count; i++) {
        free(inventory[i]);
    }
    item_count = 0;
    printf("Freed all inventory items...\n");
}

int main() {
    printf("Welcome to the Inventory System!\n");

    add_item("Apples", 50);
    add_item("Bananas", 30);
    add_item("Oranges", 20);

    display_inventory();

    remove_item("Bananas");
    display_inventory();

    add_item("Pears", 10);
    add_item("Grapes", 15);

    display_inventory();

    free_inventory();
    return 0;
}