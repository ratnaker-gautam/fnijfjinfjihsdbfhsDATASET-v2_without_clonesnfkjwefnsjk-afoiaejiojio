//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>

// Global variables
int num_items = 0;
int inventory[100];
int total_value = 0;

// Function to add items to inventory
void add_item(int item_id, int quantity) {
    // Check if inventory is full
    if (num_items >= 100) {
        printf("Inventory is full!\n");
        return;
    }

    // Add item to inventory
    inventory[num_items] = item_id;
    num_items++;
    total_value += item_id * quantity;
    printf("Item %d added to inventory with quantity %d\n", item_id, quantity);
}

// Function to remove items from inventory
void remove_item(int item_id, int quantity) {
    // Check if item exists in inventory
    if (item_id < 0 || item_id > num_items) {
        printf("Item not found in inventory!\n");
        return;
    }

    // Remove item from inventory
    if (inventory[item_id] <= quantity) {
        printf("Cannot remove more items than available in inventory!\n");
        return;
    }
    inventory[item_id] -= quantity;
    total_value -= quantity * inventory[item_id];
    printf("Item %d removed from inventory with quantity %d\n", item_id, quantity);
}

// Function to display inventory
void display_inventory() {
    printf("Inventory:\n");
    for (int i = 0; i < num_items; i++) {
        printf("%d: %d items with a total value of %d\n", i, inventory[i], inventory[i] * total_value);
    }
}

// Function to calculate total value
void calculate_total_value() {
    printf("Total value: %d\n", total_value);
}

int main() {
    // Initialize inventory and total value
    for (int i = 0; i < 100; i++) {
        inventory[i] = -1;
    }
    total_value = 0;

    // Add items to inventory
    add_item(1, 10);
    add_item(2, 5);
    add_item(3, 15);
    add_item(4, 20);

    // Display inventory
    display_inventory();

    // Calculate total value
    calculate_total_value();

    // Remove items from inventory
    remove_item(1, 5);
    remove_item(2, 2);
    remove_item(3, 10);

    // Display updated inventory
    display_inventory();

    // Calculate total value again
    calculate_total_value();

    return 0;
}