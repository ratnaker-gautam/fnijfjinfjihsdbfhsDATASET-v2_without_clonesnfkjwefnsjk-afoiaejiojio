//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 30
#define MAX_DESCRIPTION_LENGTH 100

// Structure to represent an item in the warehouse
typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
    float price;
} item_t;

// Function to add an item to the warehouse
void add_item(item_t *items, int *num_items, char *name, char *description, int quantity, float price) {
    // Check if the warehouse is full
    if (*num_items >= MAX_ITEMS) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    // Copy the item data into the warehouse
    strcpy(items[*num_items].name, name);
    strcpy(items[*num_items].description, description);
    items[*num_items].quantity = quantity;
    items[*num_items].price = price;

    // Increment the number of items in the warehouse
    (*num_items)++;
}

// Function to remove an item from the warehouse
void remove_item(item_t *items, int *num_items, char *name) {
    // Find the item to be removed
    int index = -1;
    for (int i = 0; i < *num_items; i++) {
        if (strcmp(items[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the item was found
    if (index == -1) {
        printf("Error: Item not found.\n");
        return;
    }

    // Remove the item from the warehouse
    for (int i = index; i < *num_items - 1; i++) {
        items[i] = items[i + 1];
    }

    // Decrement the number of items in the warehouse
    (*num_items)--;
}

// Function to print the inventory of the warehouse
void print_inventory(item_t *items, int num_items) {
    // Print the header
    printf("Inventory:\n");
    printf("%-30s %-100s %-10s %-10s\n", "Name", "Description", "Quantity", "Price");

    // Print the items
    for (int i = 0; i < num_items; i++) {
        printf("%-30s %-100s %-10d %-10.2f\n", items[i].name, items[i].description, items[i].quantity, items[i].price);
    }
}

// Main function
int main() {
    // Initialize the warehouse
    item_t items[MAX_ITEMS];
    int num_items = 0;

    // Add some items to the warehouse
    add_item(items, &num_items, "Apple", "A red fruit", 10, 1.00);
    add_item(items, &num_items, "Orange", "A citrus fruit", 5, 1.50);
    add_item(items, &num_items, "Banana", "A yellow fruit", 15, 2.00);

    // Print the inventory
    print_inventory(items, num_items);

    // Remove an item from the warehouse
    remove_item(items, &num_items, "Orange");

    // Print the inventory again
    print_inventory(items, num_items);

    return 0;
}