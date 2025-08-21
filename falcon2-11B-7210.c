//Falcon2-11B DATASET v1.0 Category: Warehouse Management System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct item {
    char name[50];
    int quantity;
    int price;
} item;

typedef struct warehouse {
    item items[100];
    int count;
} warehouse;

void create_item(item *item, const char* name, int quantity, int price) {
    strncpy(item->name, name, 50);
    item->quantity = quantity;
    item->price = price;
}

void print_item(item item) {
    printf("Item Name: %s\n", item.name);
    printf("Quantity: %d\n", item.quantity);
    printf("Price: %d\n", item.price);
}

void create_warehouse(warehouse *warehouse) {
    warehouse->count = 0;
}

void add_item_to_warehouse(warehouse *warehouse, item item) {
    if (warehouse->count < 100) {
        warehouse->items[warehouse->count] = item;
        warehouse->count++;
    } else {
        printf("Warehouse is full.\n");
    }
}

void print_warehouse(warehouse warehouse) {
    printf("Warehouse:\n");
    for (int i = 0; i < warehouse.count; i++) {
        print_item(warehouse.items[i]);
        printf("\n");
    }
}

int main() {
    warehouse warehouse;
    create_warehouse(&warehouse);
    create_item(&warehouse.items[0], "Chair", 10, 100);
    create_item(&warehouse.items[1], "Table", 5, 200);
    add_item_to_warehouse(&warehouse, warehouse.items[0]);
    add_item_to_warehouse(&warehouse, warehouse.items[1]);
    print_warehouse(warehouse);
    return 0;
}