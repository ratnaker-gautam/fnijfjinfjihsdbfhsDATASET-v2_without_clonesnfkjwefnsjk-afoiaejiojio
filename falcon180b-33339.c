//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of items that can be stored in the warehouse
#define MAX_ITEMS 100

// Define the structure of an item in the warehouse
typedef struct {
    char name[50];
    int quantity;
} Item;

// Declare the global array of items in the warehouse
Item warehouse[MAX_ITEMS];

// Declare the number of items currently stored in the warehouse
int num_items = 0;

// Function to add an item to the warehouse
void add_item(char* name, int quantity) {
    // Check if there is space left in the warehouse
    if (num_items >= MAX_ITEMS) {
        printf("Warehouse is full, cannot add item.\n");
        return;
    }

    // Add the item to the warehouse
    strcpy(warehouse[num_items].name, name);
    warehouse[num_items].quantity = quantity;
    num_items++;

    printf("Item added to warehouse: %s (%d units)\n", name, quantity);
}

// Function to remove an item from the warehouse
void remove_item(char* name) {
    // Search for the item in the warehouse
    int i;
    for (i = 0; i < num_items; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            // Remove the item from the warehouse
            num_items--;

            // Shift the remaining items to fill the gap
            int j;
            for (j = i; j < num_items; j++) {
                strcpy(warehouse[j].name, warehouse[j+1].name);
                warehouse[j].quantity = warehouse[j+1].quantity;
            }

            printf("Item removed from warehouse: %s\n", name);
            return;
        }
    }

    printf("Item not found in warehouse.\n");
}

// Function to display the contents of the warehouse
void display_warehouse() {
    printf("Warehouse contents:\n");
    printf("------------------\n");
    int i;
    for (i = 0; i < num_items; i++) {
        printf("%-30s %d\n", warehouse[i].name, warehouse[i].quantity);
    }
}

// Main function
int main() {
    // Initialize the warehouse
    num_items = 0;
    strcpy(warehouse[0].name, "Romeo");
    warehouse[0].quantity = 1;
    num_items++;

    strcpy(warehouse[1].name, "Juliet");
    warehouse[1].quantity = 1;
    num_items++;

    display_warehouse();

    // Test adding and removing items
    add_item("Mercutio", 3);
    remove_item("Romeo");
    display_warehouse();

    return 0;
}