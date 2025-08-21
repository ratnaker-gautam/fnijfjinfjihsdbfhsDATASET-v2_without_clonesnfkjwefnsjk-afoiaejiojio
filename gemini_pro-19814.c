//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: secure
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    int quantity;
    float price;
} item;

item inventory[MAX_ITEMS];
int num_items = 0;

// Function to add an item to the inventory
void add_item(char *name, int quantity, float price) {
    // Check if the inventory is full
    if (num_items == MAX_ITEMS) {
        printf("Inventory is full!\n");
        return;
    }

    // Copy the item data into the inventory
    strcpy(inventory[num_items].name, name);
    inventory[num_items].quantity = quantity;
    inventory[num_items].price = price;

    // Increment the number of items in the inventory
    num_items++;
}

// Function to remove an item from the inventory
void remove_item(char *name) {
    // Find the item in the inventory
    int index = -1;
    for (int i = 0; i < num_items; i++) {
        if (strcmp(inventory[i].name, name) == 0) {
            index = i;
            break;
        }
    }

    // Check if the item was found
    if (index == -1) {
        printf("Item not found!\n");
        return;
    }

    // Shift the items after the removed item to the left
    for (int i = index; i < num_items - 1; i++) {
        inventory[i] = inventory[i + 1];
    }

    // Decrement the number of items in the inventory
    num_items--;
}

// Function to print the inventory
void print_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%s %d %f\n", inventory[i].name, inventory[i].quantity, inventory[i].price);
    }
}

int main() {
    // Add some items to the inventory
    add_item("Apple", 10, 1.0);
    add_item("Orange", 5, 1.5);
    add_item("Banana", 15, 2.0);

    // Print the inventory
    print_inventory();

    // Remove an item from the inventory
    remove_item("Orange");

    // Print the inventory again
    print_inventory();

    return 0;
}