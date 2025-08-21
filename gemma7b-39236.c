//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the warehouse
#define MAX_ITEMS 100

// Define the structure of an item
typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

// Create an array of items
Item items[MAX_ITEMS];

// Function to add an item to the warehouse
void addItem(char *name, int quantity, float price) {
    // Iterate over the array of items to find an empty slot
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            // Copy the item name, quantity, and price into the empty slot
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot is found, print an error message
    printf("Error: The warehouse is full.\n");
}

// Function to remove an item from the warehouse
void removeItem(char *name) {
    // Iterate over the array of items to find the item to remove
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            // Reduce the quantity of the item by one
            items[i].quantity--;

            // If the quantity of the item is zero, remove the item from the array
            if (items[i].quantity == 0) {
                items[i].quantity = 0;
            }

            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: The item does not exist.\n");
}

// Function to update the price of an item
void updatePrice(char *name, float newPrice) {
    // Iterate over the array of items to find the item to update
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            // Update the price of the item
            items[i].price = newPrice;

            return;
        }
    }

    // If the item is not found, print an error message
    printf("Error: The item does not exist.\n");
}

int main() {
    // Add some items to the warehouse
    addItem("Apple", 10, 1.25);
    addItem("Banana", 5, 1.50);
    addItem("Orange", 7, 1.75);

    // Remove some items from the warehouse
    removeItem("Banana");
    removeItem("Orange");

    // Update the price of an item
    updatePrice("Apple", 1.50);

    // Print the items in the warehouse
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }

    return 0;
}