//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: innovative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

// Structure to represent an item in the warehouse
typedef struct item {
    int id;
    char name[MAX_NAME_LEN];
    int quantity;
    double price;
} item_t;

// Array to store the items in the warehouse
item_t warehouse[MAX_ITEMS];

// Number of items in the warehouse
int num_items = 0;

//Function to add a new item to the warehouse
void add_item(item_t item) {
    // Check if the warehouse is full
    if (num_items == MAX_ITEMS) {
        printf("Error: Warehouse is full\n");
        return;
    }

    // Add the item to the warehouse
    warehouse[num_items] = item;

    // Increment the number of items in the warehouse
    num_items++;
}

// Function to remove an item from the warehouse
void remove_item(int id) {
    // Find the item to be removed
    int index = -1;
    for (int i = 0; i < num_items; i++) {
        if (warehouse[i].id == id) {
            index = i;
            break;
        }
    }

    // Check if the item was found
    if (index == -1) {
        printf("Error: Item not found\n");
        return;
    }

    // Remove the item from the warehouse
    for (int i = index + 1; i < num_items; i++) {
        warehouse[i - 1] = warehouse[i];
    }

    // Decrement the number of items in the warehouse
    num_items--;
}

// Function to search for an item in the warehouse
item_t *search_item(int id) {
    // Find the item in the warehouse
    for (int i = 0; i < num_items; i++) {
        if (warehouse[i].id == id) {
            return &warehouse[i];
        }
    }

    // Item not found
    return NULL;
}

// Function to print the items in the warehouse
void print_items() {
    printf("Items in the warehouse:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d %s %d %.2f\n", warehouse[i].id, warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
    }
}

// Main function
int main() {
    // Add some items to the warehouse
    item_t item1 = {1, "Apple", 10, 1.00};
    add_item(item1);
    item_t item2 = {2, "Orange", 5, 1.50};
    add_item(item2);
    item_t item3 = {3, "Banana", 20, 0.75};
    add_item(item3);

    // Print the items in the warehouse
    printf("Items in the warehouse:\n");
    print_items();

    // Search for an item in the warehouse
    item_t *item = search_item(2);
    if (item != NULL) {
        printf("Item found: %d %s %d %.2f\n", item->id, item->name, item->quantity, item->price);
    } else {
        printf("Item not found\n");
    }

    // Remove an item from the warehouse
    remove_item(1);

    // Print the items in the warehouse
    printf("Items in the warehouse:\n");
    print_items();

    return 0;
}