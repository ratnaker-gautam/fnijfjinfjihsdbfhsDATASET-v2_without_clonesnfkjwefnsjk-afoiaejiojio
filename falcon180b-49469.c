//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 100
#define MAX_ITEM_SIZE 100

typedef struct {
    int id;
    char name[MAX_ITEM_SIZE];
    int quantity;
    int location;
} Item;

typedef struct {
    int id;
    char name[MAX_WAREHOUSE_SIZE];
    int items_count;
    Item items[MAX_WAREHOUSE_SIZE];
} Warehouse;

void create_warehouse(Warehouse* warehouse) {
    warehouse->id = 1;
    strcpy(warehouse->name, "Main Warehouse");
    warehouse->items_count = 0;
}

void create_item(Item* item) {
    item->id = 1;
    strcpy(item->name, "Widget");
    item->quantity = 100;
    item->location = 1;
}

void add_item_to_warehouse(Warehouse* warehouse, Item* item) {
    if (warehouse->items_count >= MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    warehouse->items[warehouse->items_count++] = *item;
}

void remove_item_from_warehouse(Warehouse* warehouse, int item_id) {
    int i;
    for (i = 0; i < warehouse->items_count; i++) {
        if (warehouse->items[i].id == item_id) {
            memmove(&warehouse->items[i], &warehouse->items[i + 1], sizeof(Item) * (warehouse->items_count - i - 1));
            warehouse->items_count--;
            return;
        }
    }
    printf("Item not found.\n");
}

void print_warehouse_items(Warehouse* warehouse) {
    printf("Warehouse Items:\n");
    printf("ID\tName\tQuantity\tLocation\n");
    int i;
    for (i = 0; i < warehouse->items_count; i++) {
        printf("%d\t%s\t%d\t%d\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].location);
    }
}

int main() {
    Warehouse warehouse;
    create_warehouse(&warehouse);
    Item item;
    create_item(&item);
    add_item_to_warehouse(&warehouse, &item);
    print_warehouse_items(&warehouse);
    remove_item_from_warehouse(&warehouse, 1);
    print_warehouse_items(&warehouse);
    return 0;
}