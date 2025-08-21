//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000

typedef struct {
    char name[50];
    int quantity;
    int location;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int num_items;
} Warehouse;

void initialize_warehouse(Warehouse *warehouse) {
    warehouse->num_items = 0;
}

void add_item(Warehouse *warehouse, char *name, int quantity, int location) {
    if (warehouse->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }

    strcpy(warehouse->items[warehouse->num_items].name, name);
    warehouse->items[warehouse->num_items].quantity = quantity;
    warehouse->items[warehouse->num_items].location = location;

    warehouse->num_items++;
}

void remove_item(Warehouse *warehouse, char *name) {
    int i;

    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->num_items--;

            if (i < warehouse->num_items) {
                memmove(&warehouse->items[i], &warehouse->items[i+1], sizeof(Item) * (warehouse->num_items - i));
            }

            break;
        }
    }
}

void print_warehouse(Warehouse *warehouse) {
    int i;

    printf("Warehouse Contents:\n");
    for (i = 0; i < warehouse->num_items; i++) {
        printf("%s - Quantity: %d - Location: %d\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].location);
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_item(&warehouse, "Apples", 100, 1);
    add_item(&warehouse, "Oranges", 50, 2);
    add_item(&warehouse, "Bananas", 25, 3);

    print_warehouse(&warehouse);

    remove_item(&warehouse, "Apples");

    print_warehouse(&warehouse);

    return 0;
}