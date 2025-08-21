//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct item {
    int id;
    char name[20];
    int quantity;
} item_t;

typedef struct warehouse {
    item_t items[MAX_ITEMS];
    int count;
} warehouse_t;

void initialize_warehouse(warehouse_t *warehouse) {
    warehouse->count = 0;
}

void add_item_to_warehouse(warehouse_t *warehouse, int id, char *name, int quantity) {
    item_t new_item;
    new_item.id = id;
    strcpy(new_item.name, name);
    new_item.quantity = quantity;
    warehouse->items[warehouse->count] = new_item;
    warehouse->count++;
}

void remove_item_from_warehouse(warehouse_t *warehouse, int id) {
    int index = -1;
    for (int i = 0; i < warehouse->count; i++) {
        if (warehouse->items[i].id == id) {
            index = i;
            break;
        }
    }
    if (index!= -1) {
        for (int i = index; i < warehouse->count - 1; i++) {
            warehouse->items[i] = warehouse->items[i + 1];
        }
        warehouse->count--;
    }
}

void print_warehouse(warehouse_t *warehouse) {
    printf("Warehouse\n");
    for (int i = 0; i < warehouse->count; i++) {
        printf("ID: %d, Name: %s, Quantity: %d\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    warehouse_t warehouse;
    initialize_warehouse(&warehouse);
    add_item_to_warehouse(&warehouse, 1, "Item 1", 10);
    add_item_to_warehouse(&warehouse, 2, "Item 2", 20);
    add_item_to_warehouse(&warehouse, 3, "Item 3", 30);
    print_warehouse(&warehouse);
    remove_item_from_warehouse(&warehouse, 1);
    print_warehouse(&warehouse);
    return 0;
}