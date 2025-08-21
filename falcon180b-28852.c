//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

// Define the maximum number of items that can be stored in the warehouse
#define MAX_ITEMS 100

// Define the structure of an item in the warehouse
typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

// Define the structure of the warehouse
typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Warehouse;

// Function to initialize the warehouse with default values
void init_warehouse(Warehouse *warehouse) {
    warehouse->num_items = 0;
}

// Function to add an item to the warehouse
void add_item(Warehouse *warehouse, char *name, int quantity, float price) {
    if (warehouse->num_items >= MAX_ITEMS) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    strcpy(warehouse->items[warehouse->num_items].name, name);
    warehouse->items[warehouse->num_items].quantity = quantity;
    warehouse->items[warehouse->num_items].price = price;

    warehouse->num_items++;
}

// Function to remove an item from the warehouse
void remove_item(Warehouse *warehouse, char *name) {
    int i;

    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->num_items--;

            if (i < warehouse->num_items) {
                memmove(&warehouse->items[i], &warehouse->items[i+1], sizeof(Item) * (warehouse->num_items - i));
            }

            return;
        }
    }

    printf("Error: Item not found in warehouse.\n");
}

// Function to display the contents of the warehouse
void display_warehouse(Warehouse *warehouse) {
    int i;

    for (i = 0; i < warehouse->num_items; i++) {
        printf("%s - %d units - %.2f gold coins each\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

// Function to search for an item in the warehouse by name
bool search_item(Warehouse *warehouse, char *name) {
    int i;

    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            return true;
        }
    }

    return false;
}

// Main function
int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_item(&warehouse, "Sword", 50, 10.0);
    add_item(&warehouse, "Shield", 30, 5.0);
    add_item(&warehouse, "Helmet", 20, 8.0);

    display_warehouse(&warehouse);

    remove_item(&warehouse, "Shield");

    display_warehouse(&warehouse);

    if (search_item(&warehouse, "Sword")) {
        printf("Sword found in warehouse.\n");
    } else {
        printf("Sword not found in warehouse.\n");
    }

    return 0;
}