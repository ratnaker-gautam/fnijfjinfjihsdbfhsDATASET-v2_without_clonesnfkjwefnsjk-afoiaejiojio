//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000

// Define the structure of a warehouse
typedef struct {
    char name[50];
    int size;
    int capacity;
    int current_stock;
} Warehouse;

// Function to initialize a warehouse
void init_warehouse(Warehouse* w, char* name, int size, int capacity) {
    strcpy(w->name, name);
    w->size = size;
    w->capacity = capacity;
    w->current_stock = 0;
}

// Function to add items to a warehouse
void add_items(Warehouse* w, int quantity) {
    if (w->current_stock + quantity <= w->capacity) {
        w->current_stock += quantity;
    } else {
        printf("Error: Warehouse is full.\n");
    }
}

// Function to remove items from a warehouse
void remove_items(Warehouse* w, int quantity) {
    if (w->current_stock >= quantity) {
        w->current_stock -= quantity;
    } else {
        printf("Error: Not enough items in warehouse.\n");
    }
}

// Function to display the current stock of a warehouse
void display_stock(Warehouse* w) {
    printf("Current stock in %s: %d\n", w->name, w->current_stock);
}

int main() {
    // Initialize two warehouses
    Warehouse w1, w2;
    init_warehouse(&w1, "Warehouse 1", 500, 1000);
    init_warehouse(&w2, "Warehouse 2", 200, 500);

    // Add items to the warehouses
    add_items(&w1, 200);
    add_items(&w2, 100);

    // Display the current stock of the warehouses
    display_stock(&w1);
    display_stock(&w2);

    // Remove items from the warehouses
    remove_items(&w1, 50);
    remove_items(&w2, 25);

    // Display the current stock of the warehouses again
    display_stock(&w1);
    display_stock(&w2);

    return 0;
}