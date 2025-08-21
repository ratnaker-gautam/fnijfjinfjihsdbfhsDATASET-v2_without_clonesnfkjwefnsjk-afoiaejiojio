//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Warehouse structure
typedef struct {
    char name[50];
    int quantity;
    double price;
} Item;

// Warehouse database
Item warehouse[100];

// Add an item to the warehouse
void add_item(Item item) {
    int i;

    // Find an empty slot in the warehouse
    for (i = 0; i < 100; i++) {
        if (warehouse[i].quantity == 0) {
            warehouse[i] = item;
            break;
        }
    }
}

// Remove an item from the warehouse
void remove_item(char *name) {
    int i;

    // Find the item in the warehouse
    for (i = 0; i < 100; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            warehouse[i].quantity = 0;
            break;
        }
    }
}

// Get the quantity of an item in the warehouse
int get_quantity(char *name) {
    int i;

    // Find the item in the warehouse
    for (i = 0; i < 100; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            return warehouse[i].quantity;
        }
    }

    // Item not found
    return -1;
}

// Get the price of an item in the warehouse
double get_price(char *name) {
    int i;

    // Find the item in the warehouse
    for (i = 0; i < 100; i++) {
        if (strcmp(warehouse[i].name, name) == 0) {
            return warehouse[i].price;
        }
    }

    // Item not found
    return -1;
}

// Print the contents of the warehouse
void print_warehouse() {
    int i;

    printf("Name\tQuantity\tPrice\n");
    for (i = 0; i < 100; i++) {
        if (warehouse[i].quantity > 0) {
            printf("%s\t%d\t%.2f\n", warehouse[i].name, warehouse[i].quantity, warehouse[i].price);
        }
    }
}

// Main function
int main() {
    // Add some items to the warehouse
    add_item((Item) {"Sugar", 50, 1.50});
    add_item((Item) {"Flour", 25, 2.00});
    add_item((Item) {"Eggs", 100, 3.00});

    // Print the contents of the warehouse
    print_warehouse();

    // Remove an item from the warehouse
    remove_item("Eggs");

    // Print the contents of the warehouse again
    print_warehouse();

    return 0;
}