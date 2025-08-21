//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the store
#define MAX_ITEMS 100

// Define the structure of an item
typedef struct item {
    char name[20];
    int quantity;
    float price;
} item;

// Create an array of items
item items[MAX_ITEMS];

// Function to add an item to the store
void add_item(char *name, int quantity, float price) {
    // Iterate over the array of items to find an empty slot
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            // Copy the item name, quantity, and price into the array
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
    // Iterate over the array of items to find the item to remove
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            // Set the quantity of the item to 0
            items[i].quantity = 0;
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: The item does not exist.\n");
}

// Function to update the quantity of an item
void update_quantity(char *name, int quantity) {
    // Iterate over the array of items to find the item to update
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            // Update the quantity of the item
            items[i].quantity = quantity;
            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: The item does not exist.\n");
}

// Function to display the items in the store
void display_items() {
    // Print the list of items
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s (%d) - $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    // Add some items to the store
    add_item("Apple", 10, 1.20);
    add_item("Banana", 5, 1.30);
    add_item("Orange", 7, 1.40);

    // Display the items in the store
    display_items();

    // Remove an item from the store
    remove_item("Banana");

    // Display the items in the store after removing the item
    display_items();

    // Update the quantity of an item
    update_quantity("Apple", 15);

    // Display the items in the store after updating the quantity
    display_items();

    return 0;
}