//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

// Structure to store inventory details
struct inventory {
    char item[20];
    int quantity;
};

// Structure to store warehouse details
struct warehouse {
    char name[20];
    int capacity;
};

// Function to add inventory to warehouse
void add_inventory(struct inventory *inventory, struct warehouse *warehouse) {
    // Check if the warehouse has enough capacity
    if (inventory->quantity > warehouse->capacity) {
        printf("Error: Warehouse does not have enough capacity.\n");
        return;
    }

    // Add the inventory to the warehouse
    warehouse->capacity -= inventory->quantity;
    printf("Inventory added to warehouse '%s'.\n", warehouse->name);
}

// Function to remove inventory from warehouse
void remove_inventory(struct inventory *inventory, struct warehouse *warehouse) {
    // Check if the warehouse has enough inventory
    if (inventory->quantity <= 0) {
        printf("Error: Warehouse does not have enough inventory.\n");
        return;
    }

    // Remove the inventory from the warehouse
    inventory->quantity -= 1;
    printf("Inventory removed from warehouse '%s'.\n", warehouse->name);
}

// Function to display inventory of warehouse
void display_inventory(struct inventory *inventory, struct warehouse *warehouse) {
    printf("Inventory details:\n");
    printf("Item: %s\n", inventory->item);
    printf("Quantity: %d\n", inventory->quantity);
}

// Function to display warehouse details
void display_warehouse(struct warehouse *warehouse) {
    printf("Warehouse details:\n");
    printf("Name: %s\n", warehouse->name);
    printf("Capacity: %d\n", warehouse->capacity);
}

// Function to display all inventory details
void display_all_inventory(struct inventory *inventory, struct warehouse *warehouse) {
    printf("All inventory details:\n");
    display_inventory(inventory, warehouse);
}

// Function to display all warehouse details
void display_all_warehouse(struct warehouse *warehouse) {
    printf("All warehouse details:\n");
    display_warehouse(warehouse);
}

// Main function
int main() {
    // Create warehouse structure
    struct warehouse warehouse1 = { "Warehouse 1", 100 };

    // Create inventory structure
    struct inventory inventory1 = { "Item 1", 20 };

    // Add inventory to warehouse
    add_inventory(&inventory1, &warehouse1);

    // Remove inventory from warehouse
    remove_inventory(&inventory1, &warehouse1);

    // Display inventory details
    display_inventory(&inventory1, &warehouse1);

    // Display all inventory details
    display_all_inventory(&inventory1, &warehouse1);

    // Display warehouse details
    display_warehouse(&warehouse1);

    // Display all warehouse details
    display_all_warehouse(&warehouse1);

    return 0;
}