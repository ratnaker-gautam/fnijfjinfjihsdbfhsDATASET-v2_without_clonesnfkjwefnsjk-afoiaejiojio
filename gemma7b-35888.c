//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: portable
#include <stdio.h>
#include <stdlib.h>

// Define the number of items in the store
#define NUM_ITEMS 10

// Define the structure of an item
typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

// Create an array of items
Item items[NUM_ITEMS] = {
    {"Item 1", 10, 10.0},
    {"Item 2", 5, 12.0},
    {"Item 3", 7, 15.0},
    {"Item 4", 8, 17.0},
    {"Item 5", 3, 19.0},
    {"Item 6", 6, 20.0},
    {"Item 7", 2, 22.0},
    {"Item 8", 4, 23.0},
    {"Item 9", 1, 25.0},
    {"Item 10", 9, 27.0}
};

// Function to add an item to the store
void add_item(char *name, int quantity, double price) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot is found, print an error message
    printf("Error: The store is full.\n");
}

// Function to remove an item from the store
void remove_item(char *name) {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            items[i].quantity = 0;
            items[i].price = 0.0;
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: The item does not exist.\n");
}

// Function to list all items in the store
void list_items() {
    for (int i = 0; i < NUM_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    // Add an item to the store
    add_item("Item 11", 12, 29.0);

    // Remove an item from the store
    remove_item("Item 2");

    // List all items in the store
    list_items();

    return 0;
}