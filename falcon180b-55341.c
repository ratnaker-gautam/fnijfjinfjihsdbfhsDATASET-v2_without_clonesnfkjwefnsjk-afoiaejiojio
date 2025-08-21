//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSES 10
#define MAX_ITEMS_PER_WAREHOUSE 100
#define MAX_ITEM_NAME_LENGTH 50

// Structure for warehouse
typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int items[MAX_ITEMS_PER_WAREHOUSE];
    int num_items;
} Warehouse;

// Function to initialize a warehouse
void init_warehouse(Warehouse *w) {
    strcpy(w->name, "");
    w->num_items = 0;
    for (int i = 0; i < MAX_ITEMS_PER_WAREHOUSE; i++) {
        w->items[i] = 0;
    }
}

// Function to add an item to a warehouse
void add_item(Warehouse *w, int item) {
    if (w->num_items == MAX_ITEMS_PER_WAREHOUSE) {
        printf("Warehouse is full!\n");
        return;
    }
    w->items[w->num_items] = item;
    w->num_items++;
}

// Function to remove an item from a warehouse
void remove_item(Warehouse *w, int item) {
    for (int i = 0; i < w->num_items; i++) {
        if (w->items[i] == item) {
            w->items[i] = 0;
            w->num_items--;
            return;
        }
    }
    printf("Item not found!\n");
}

// Function to print the contents of a warehouse
void print_warehouse(Warehouse *w) {
    printf("Warehouse: %s\n", w->name);
    printf("Items:\n");
    for (int i = 0; i < w->num_items; i++) {
        printf("%d ", w->items[i]);
    }
    printf("\n");
}

// Function to update the name of a warehouse
void update_warehouse_name(Warehouse *w, char *new_name) {
    strcpy(w->name, new_name);
}

int main() {
    // Initialize warehouses
    Warehouse w1, w2;
    init_warehouse(&w1);
    init_warehouse(&w2);

    // Add items to warehouses
    add_item(&w1, 10);
    add_item(&w1, 20);
    add_item(&w2, 30);
    add_item(&w2, 40);

    // Print warehouses
    print_warehouse(&w1);
    print_warehouse(&w2);

    // Remove items from warehouses
    remove_item(&w1, 10);
    remove_item(&w2, 40);

    // Print warehouses again
    print_warehouse(&w1);
    print_warehouse(&w2);

    // Update warehouse names
    update_warehouse_name(&w1, "Warehouse A");
    update_warehouse_name(&w2, "Warehouse B");

    // Print warehouses again
    print_warehouse(&w1);
    print_warehouse(&w2);

    return 0;
}