//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the store
#define MAX_ITEMS 100

// Define the structure of an item
typedef struct item {
    char name[50];
    int quantity;
    float price;
} item;

// Create an array of items
item items[MAX_ITEMS];

// Function to add an item to the store
void add_item(char *name, int quantity, float price) {
    // Find an empty slot in the array
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}

    // If an empty slot is found, create a new item
    if (i < MAX_ITEMS) {
        items[i].name[0] = '\0';
        strcpy(items[i].name, name);
        items[i].quantity = quantity;
        items[i].price = price;
    } else {
        printf("Error: The store is full.\n");
    }
}

// Function to remove an item from the store
void remove_item(char *name) {
    // Find the item to remove
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            break;
        }
    }

    // If the item is not found, print an error message
    if (i == MAX_ITEMS) {
        printf("Error: Item not found.\n");
    }
}

// Function to list all items in the store
void list_items() {
    // Print the list of items
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s, %d, %f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

// Main function
int main() {
    // Add some items to the store
    add_item("Acetaminophen", 100, 5.0);
    add_item("Ibuprofen", 50, 6.0);
    add_item("Tylenol", 25, 4.5);

    // List all items in the store
    list_items();

    // Remove an item from the store
    remove_item("Ibuprofen");

    // List all items in the store after removal
    list_items();

    return 0;
}