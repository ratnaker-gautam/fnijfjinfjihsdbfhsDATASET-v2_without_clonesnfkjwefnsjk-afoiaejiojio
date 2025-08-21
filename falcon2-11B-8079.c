//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: scalable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_ITEMS_PER_LINE 30

typedef struct item_info {
    char name[50];
    int quantity;
} item_info_t;

typedef struct warehouse {
    item_info_t items[MAX_ITEMS];
    int num_items;
} warehouse_t;

void init_warehouse(warehouse_t *warehouse) {
    warehouse->num_items = 0;
}

void add_item(warehouse_t *warehouse, const char *name, int quantity) {
    if (warehouse->num_items == MAX_ITEMS) {
        printf("Cannot add more items. Warehouse is full.\n");
        return;
    }
    warehouse->items[warehouse->num_items].quantity = quantity;
    strcpy(warehouse->items[warehouse->num_items].name, name);
    warehouse->num_items++;
}

void print_items(const warehouse_t *warehouse) {
    int i;
    printf("Warehouse Items:\n");
    for (i = 0; i < warehouse->num_items; i++) {
        printf("%-30s %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    warehouse_t warehouse;
    init_warehouse(&warehouse);

    add_item(&warehouse, "Widgets", 10);
    add_item(&warehouse, "Gizmos", 5);
    add_item(&warehouse, "Thingamajigs", 3);

    print_items(&warehouse);

    return 0;
}