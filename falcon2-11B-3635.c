//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEMS_PER_WAREHOUSE 50

typedef struct {
    char name[20];
    int quantity;
} Item;

typedef struct {
    char name[20];
    int quantity;
    int items[MAX_ITEMS_PER_WAREHOUSE];
} Warehouse;

void add_item(Warehouse *warehouse, char *name, int quantity) {
    if (quantity > MAX_ITEMS) {
        fprintf(stderr, "Error: Item quantity exceeds maximum limit.\n");
        return;
    }
    warehouse->quantity += quantity;
    if (warehouse->quantity > MAX_ITEMS_PER_WAREHOUSE) {
        fprintf(stderr, "Error: Warehouse is full.\n");
        return;
    }
    strncpy(warehouse->name, name, sizeof(warehouse->name));
    for (int i = 0; i < quantity; i++) {
        warehouse->items[i] = i;
    }
}

void remove_item(Warehouse *warehouse, char *name, int quantity) {
    if (quantity > warehouse->quantity) {
        fprintf(stderr, "Error: Item quantity exceeds available quantity.\n");
        return;
    }
    for (int i = 0; i < quantity; i++) {
        warehouse->quantity -= 1;
    }
    strncpy(warehouse->name, name, sizeof(warehouse->name));
}

void display_warehouse(Warehouse *warehouse) {
    printf("Warehouse: %s\n", warehouse->name);
    printf("Quantity: %d\n", warehouse->quantity);
    for (int i = 0; i < warehouse->quantity; i++) {
        printf("Item %d: %s\n", i, warehouse->items[i]);
    }
}

int main() {
    Warehouse warehouse1 = {"Warehouse 1", 0};
    Warehouse warehouse2 = {"Warehouse 2", 0};

    add_item(&warehouse1, "Chair", 20);
    add_item(&warehouse2, "Table", 30);

    display_warehouse(&warehouse1);
    display_warehouse(&warehouse2);

    remove_item(&warehouse1, "Chair", 10);
    remove_item(&warehouse2, "Table", 10);

    display_warehouse(&warehouse1);
    display_warehouse(&warehouse2);

    return 0;
}