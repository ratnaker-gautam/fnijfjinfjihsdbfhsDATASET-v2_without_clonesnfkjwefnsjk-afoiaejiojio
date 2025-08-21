//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the warehouse
#define MAX_ITEMS 100

// Define the maximum length of an item name
#define MAX_ITEM_NAME_LENGTH 50

// Define the maximum length of an item description
#define MAX_ITEM_DESCRIPTION_LENGTH 255

// Define the structure of an item in the warehouse
typedef struct {
    int id;
    char name[MAX_ITEM_NAME_LENGTH];
    char description[MAX_ITEM_DESCRIPTION_LENGTH];
    int quantity;
} item;

// Define the structure of the warehouse
typedef struct {
    item items[MAX_ITEMS];
    int num_items;
} warehouse;

// Create a new warehouse
warehouse* create_warehouse() {
    warehouse* wh = malloc(sizeof(warehouse));
    wh->num_items = 0;
    return wh;
}

// Add an item to the warehouse
void add_item(warehouse* wh, item* item) {
    wh->items[wh->num_items] = *item;
    wh->num_items++;
}

// Find an item in the warehouse by its ID
item* find_item_by_id(warehouse* wh, int id) {
    for (int i = 0; i < wh->num_items; i++) {
        if (wh->items[i].id == id) {
            return &wh->items[i];
        }
    }
    return NULL;
}

// Find an item in the warehouse by its name
item* find_item_by_name(warehouse* wh, char* name) {
    for (int i = 0; i < wh->num_items; i++) {
        if (strcmp(wh->items[i].name, name) == 0) {
            return &wh->items[i];
        }
    }
    return NULL;
}

// Remove an item from the warehouse by its ID
void remove_item_by_id(warehouse* wh, int id) {
    for (int i = 0; i < wh->num_items; i++) {
        if (wh->items[i].id == id) {
            wh->items[i] = wh->items[wh->num_items - 1];
            wh->num_items--;
            return;
        }
    }
}

// Remove an item from the warehouse by its name
void remove_item_by_name(warehouse* wh, char* name) {
    for (int i = 0; i < wh->num_items; i++) {
        if (strcmp(wh->items[i].name, name) == 0) {
            wh->items[i] = wh->items[wh->num_items - 1];
            wh->num_items--;
            return;
        }
    }
}

// Print the inventory of the warehouse
void print_inventory(warehouse* wh) {
    for (int i = 0; i < wh->num_items; i++) {
        printf("Item ID: %d\n", wh->items[i].id);
        printf("Item Name: %s\n", wh->items[i].name);
        printf("Item Description: %s\n", wh->items[i].description);
        printf("Item Quantity: %d\n\n", wh->items[i].quantity);
    }
}

// Main function
int main() {
    // Create a new warehouse
    warehouse* wh = create_warehouse();

    // Add some items to the warehouse
    item item1 = {1, "Item 1", "This is item 1.", 10};
    add_item(wh, &item1);
    item item2 = {2, "Item 2", "This is item 2.", 20};
    add_item(wh, &item2);
    item item3 = {3, "Item 3", "This is item 3.", 30};
    add_item(wh, &item3);

    // Print the inventory of the warehouse
    print_inventory(wh);

    // Find an item in the warehouse by its ID
    item* item4 = find_item_by_id(wh, 2);
    if (item4 != NULL) {
        printf("Found item with ID 2: %s\n", item4->name);
    } else {
        printf("Item with ID 2 not found.\n");
    }

    // Remove an item from the warehouse by its name
    remove_item_by_name(wh, "Item 2");

    // Print the inventory of the warehouse
    print_inventory(wh);

    // Free the memory allocated for the warehouse
    free(wh);

    return 0;
}