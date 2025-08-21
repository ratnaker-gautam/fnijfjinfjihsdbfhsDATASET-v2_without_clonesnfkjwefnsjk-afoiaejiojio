//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_QUANTITY 1000

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int num_items;
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
    warehouse->num_items = 0;
}

void add_item(Warehouse *warehouse, char *name, int quantity) {
    if (warehouse->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }

    Item item;
    strcpy(item.name, name);
    item.quantity = quantity;

    warehouse->items[warehouse->num_items++] = item;
}

void print_items(Warehouse *warehouse) {
    printf("Warehouse inventory:\n");
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

void remove_item(Warehouse *warehouse, char *name) {
    for (int i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->num_items--;
            for (int j = i; j < warehouse->num_items; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            break;
        }
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_item(&warehouse, "Apples", 100);
    add_item(&warehouse, "Oranges", 200);
    add_item(&warehouse, "Bananas", 300);

    print_items(&warehouse);

    remove_item(&warehouse, "Apples");

    print_items(&warehouse);

    return 0;
}