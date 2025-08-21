//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_WAREHOUSES 10

struct item {
    char name[50];
    int quantity;
    int price;
};

struct warehouse {
    char name[50];
    struct item items[MAX_ITEMS];
    int num_items;
};

void create_warehouse(struct warehouse *warehouse, char *name) {
    strcpy(warehouse->name, name);
    warehouse->num_items = 0;
}

void add_item(struct warehouse *warehouse, struct item item) {
    if (warehouse->num_items >= MAX_ITEMS) {
        printf("Warehouse is full!\n");
        return;
    }
    strcpy(warehouse->items[warehouse->num_items].name, item.name);
    warehouse->items[warehouse->num_items].quantity = item.quantity;
    warehouse->items[warehouse->num_items].price = item.price;
    warehouse->num_items++;
}

void display_warehouse(struct warehouse warehouse) {
    printf("Warehouse %s:\n", warehouse.name);
    for (int i = 0; i < warehouse.num_items; i++) {
        printf("Item %d: %s - Quantity: %d - Price: %d gold coins\n", i+1, warehouse.items[i].name, warehouse.items[i].quantity, warehouse.items[i].price);
    }
}

void main() {
    struct warehouse warehouses[MAX_WAREHOUSES];
    int num_warehouses = 0;

    create_warehouse(&warehouses[num_warehouses], "King's Landing");
    num_warehouses++;

    create_warehouse(&warehouses[num_warehouses], "Winterfell");
    num_warehouses++;

    add_item(&warehouses[0], (struct item) {"Swords", 50, 100});
    add_item(&warehouses[0], (struct item) {"Armor", 30, 200});

    add_item(&warehouses[1], (struct item) {"Furs", 100, 50});
    add_item(&warehouses[1], (struct item) {"Ale", 200, 10});

    display_warehouse(warehouses[0]);
    display_warehouse(warehouses[1]);
}