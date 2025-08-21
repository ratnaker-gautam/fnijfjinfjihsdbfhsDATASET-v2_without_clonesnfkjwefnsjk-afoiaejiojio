//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: Ken Thompson
// A Ken Thompson-style Warehouse Management System in C

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define constants
#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 20
#define MAX_DESC_LENGTH 50
#define MAX_QUANTITY 1000

// Define data structures
typedef struct {
    char name[MAX_NAME_LENGTH];
    char desc[MAX_DESC_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Warehouse;

// Function prototypes
void init_warehouse(Warehouse *warehouse);
void add_item(Warehouse *warehouse, char *name, char *desc, int quantity);
void remove_item(Warehouse *warehouse, char *name);
void update_item(Warehouse *warehouse, char *name, int quantity);
void print_warehouse(Warehouse *warehouse);

// Implement functions
void init_warehouse(Warehouse *warehouse) {
    warehouse->num_items = 0;
}

void add_item(Warehouse *warehouse, char *name, char *desc, int quantity) {
    if (warehouse->num_items == MAX_ITEMS) {
        printf("Warehouse is full, cannot add more items\n");
        return;
    }

    Item *new_item = &warehouse->items[warehouse->num_items];
    strcpy(new_item->name, name);
    strcpy(new_item->desc, desc);
    new_item->quantity = quantity;
    warehouse->num_items++;
}

void remove_item(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->num_items--;
            memmove(&warehouse->items[i], &warehouse->items[i + 1], (warehouse->num_items - i) * sizeof(Item));
            break;
        }
    }
}

void update_item(Warehouse *warehouse, char *name, int quantity) {
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity = quantity;
            break;
        }
    }
}

void print_warehouse(Warehouse *warehouse) {
    int i;
    printf("Warehouse contains %d items:\n", warehouse->num_items);
    for (i = 0; i < warehouse->num_items; i++) {
        printf("%s (%s) x %d\n", warehouse->items[i].name, warehouse->items[i].desc, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_item(&warehouse, "Apple", "Fresh, juicy apples", 5);
    add_item(&warehouse, "Banana", "Yellow, ripe bananas", 10);
    add_item(&warehouse, "Orange", "Oranges, just like your mom used to make", 15);

    remove_item(&warehouse, "Apple");

    update_item(&warehouse, "Banana", 7);

    print_warehouse(&warehouse);

    return 0;
}