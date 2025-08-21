//GEMINI-pro DATASET v1.0 Category: Medical Store Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of items in the medical store
#define MAX_ITEMS 100

// Define the structure of an item in the medical store
typedef struct {
    char name[50];
    char description[100];
    int quantity;
    float price;
} Item;

// Declare the array of items in the medical store
Item items[MAX_ITEMS];

// Declare the number of items in the medical store
int num_items = 0;

// Function to add an item to the medical store
void add_item(char *name, char *description, int quantity, float price) {
    // Check if the medical store is full
    if (num_items == MAX_ITEMS) {
        printf("Error: The medical store is full.\n");
        return;
    }

    // Copy the item's data into the array of items
    strcpy(items[num_items].name, name);
    strcpy(items[num_items].description, description);
    items[num_items].quantity = quantity;
    items[num_items].price = price;

    // Increment the number of items in the medical store
    num_items++;
}

// Function to remove an item from the medical store
void remove_item(char *name) {
    // Find the item in the array of items
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            break;
        }
    }

    // Check if the item was found
    if (i == num_items) {
        printf("Error: The item was not found.\n");
        return;
    }

    // Shift the items in the array to fill the gap left by the removed item
    for (i = i + 1; i < num_items; i++) {
        items[i - 1] = items[i];
    }

    // Decrement the number of items in the medical store
    num_items--;
}

// Function to search for an item in the medical store
Item *search_item(char *name) {
    // Find the item in the array of items
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return &items[i];
        }
    }

    // Return NULL if the item was not found
    return NULL;
}

// Function to print the items in the medical store
void print_items() {
    // Print the header of the table
    printf("%-20s %-50s %-10s %-10s\n", "Name", "Description", "Quantity", "Price");

    // Print the items in the table
    int i;
    for (i = 0; i < num_items; i++) {
        printf("%-20s %-50s %-10d %-10.2f\n", items[i].name, items[i].description, items[i].quantity, items[i].price);
    }
}

// Main function
int main() {
    // Add some items to the medical store
    add_item("Aspirin", "Pain reliever", 100, 0.50);
    add_item("Ibuprofen", "Pain reliever", 50, 0.75);
    add_item("Acetaminophen", "Pain reliever", 25, 0.25);
    add_item("Loratadine", "Antihistamine", 10, 1.00);
    add_item("Cetirizine", "Antihistamine", 5, 1.25);

    // Print the items in the medical store
    printf("Items in the medical store:\n");
    print_items();

    // Search for an item in the medical store
    char *name = "Ibuprofen";
    Item *item = search_item(name);

    // Check if the item was found
    if (item != NULL) {
        printf("Item found:\n");
        printf("%-20s %-50s %-10s %-10s\n", "Name", "Description", "Quantity", "Price");
        printf("%-20s %-50s %-10d %-10.2f\n", item->name, item->description, item->quantity, item->price);
    } else {
        printf("Item not found.\n");
    }

    // Remove an item from the medical store
    name = "Acetaminophen";
    remove_item(name);

    // Print the items in the medical store
    printf("Items in the medical store after removing %s:\n", name);
    print_items();

    return 0;
}