//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items
#define MAX_ITEMS 10

// Define the structure of an item
typedef struct item {
    char name[20];
    int quantity;
    float price;
} item_t;

// Create an array of items
item_t items[MAX_ITEMS];

// Function to add an item to the array
void add_item(char *name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If there is no empty slot, print an error message
    printf("Error: The inventory is full.\n");
}

// Function to remove an item from the array
void remove_item(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = 0;
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: The item is not found.\n");
}

// Function to list all items
void list_items() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

// Main function
int main() {
    // Add some items to the inventory
    add_item("Water", 10, 2.50);
    add_item("Food", 5, 4.00);
    add_item("Medicine", 3, 6.00);

    // List all items
    list_items();

    // Remove an item from the inventory
    remove_item("Food");

    // List all items again
    list_items();

    return 0;
}