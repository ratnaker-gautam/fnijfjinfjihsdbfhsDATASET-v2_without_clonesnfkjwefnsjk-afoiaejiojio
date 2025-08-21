//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Ken Thompson
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME 50

typedef struct {
    char name[MAX_NAME];
    int quantity;
    float price;
} Item;

typedef struct {
    int num_items;
    Item items[MAX_ITEMS];
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
    warehouse->num_items = 0;
}

void add_item(Warehouse *warehouse, char *name, int quantity, float price) {
    if (warehouse->num_items >= MAX_ITEMS) {
        printf("Warehouse is full\n");
        return;
    }

    Item item;
    strcpy(item.name, name);
    item.quantity = quantity;
    item.price = price;

    warehouse->items[warehouse->num_items++] = item;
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

void print_inventory(Warehouse *warehouse) {
    printf("Inventory:\n");
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%s - %d units - $%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_item(&warehouse, "Apples", 100, 0.50);
    add_item(&warehouse, "Oranges", 50, 0.75);
    add_item(&warehouse, "Bananas", 25, 0.25);

    print_inventory(&warehouse);

    remove_item(&warehouse, "Apples");

    print_inventory(&warehouse);

    return 0;
}