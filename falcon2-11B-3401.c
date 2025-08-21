//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_ITEMS_NAME 50

typedef struct item {
    char name[MAX_ITEMS_NAME];
    int quantity;
    float price;
} item_t;

typedef struct warehouse {
    item_t items[MAX_ITEMS];
    int num_items;
} warehouse_t;

void create_warehouse(warehouse_t *warehouse) {
    warehouse->num_items = 0;
}

void add_item(warehouse_t *warehouse, char *name, int quantity, float price) {
    if (warehouse->num_items == MAX_ITEMS) {
        fprintf(stderr, "Warehouse is full.\n");
        return;
    }

    strncpy(warehouse->items[warehouse->num_items].name, name, MAX_ITEMS_NAME);
    warehouse->items[warehouse->num_items].quantity = quantity;
    warehouse->items[warehouse->num_items].price = price;

    warehouse->num_items++;
}

void remove_item(warehouse_t *warehouse, char *name) {
    for (int i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            for (int j = i; j < warehouse->num_items - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }

            warehouse->num_items--;
            return;
        }
    }

    fprintf(stderr, "Item not found.\n");
}

void list_items(warehouse_t *warehouse) {
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%s - Quantity: %d, Price: $%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    warehouse_t warehouse;
    create_warehouse(&warehouse);

    add_item(&warehouse, "Item1", 10, 19.99);
    add_item(&warehouse, "Item2", 5, 29.99);

    list_items(&warehouse);

    remove_item(&warehouse, "Item2");

    list_items(&warehouse);

    return 0;
}