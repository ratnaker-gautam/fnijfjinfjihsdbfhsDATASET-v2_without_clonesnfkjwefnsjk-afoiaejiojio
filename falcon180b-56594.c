//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 100

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int num_items;
} Warehouse;

void add_item(Warehouse *warehouse, char *item_name) {
    for (int i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, item_name) == 0) {
            warehouse->items[i].quantity += 1;
            return;
        }
    }
    if (warehouse->num_items >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->items[warehouse->num_items].name, item_name);
    warehouse->items[warehouse->num_items].quantity = 1;
    warehouse->num_items += 1;
}

void remove_item(Warehouse *warehouse, char *item_name) {
    for (int i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, item_name) == 0) {
            warehouse->items[i].quantity -= 1;
            if (warehouse->items[i].quantity == 0) {
                for (int j = i; j < warehouse->num_items - 1; j++) {
                    warehouse->items[j] = warehouse->items[j + 1];
                }
                warehouse->num_items -= 1;
            }
            return;
        }
    }
    printf("Item not found.\n");
}

void display_warehouse(Warehouse *warehouse) {
    printf("Warehouse contents:\n");
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%s: %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    warehouse.num_items = 0;

    add_item(&warehouse, "Apples");
    add_item(&warehouse, "Oranges");
    add_item(&warehouse, "Bananas");

    display_warehouse(&warehouse);

    remove_item(&warehouse, "Oranges");

    display_warehouse(&warehouse);

    return 0;
}