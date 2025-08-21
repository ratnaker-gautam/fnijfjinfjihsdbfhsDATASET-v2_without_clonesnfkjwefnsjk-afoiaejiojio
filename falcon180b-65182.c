//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_DESCRIPTION_LENGTH 100
#define MAX_ITEM_QUANTITY 1000

typedef struct {
    char item_name[MAX_ITEM_NAME_LENGTH];
    char item_description[MAX_ITEM_DESCRIPTION_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int current_item_count;
} Warehouse;

void initialize_warehouse(Warehouse* warehouse) {
    warehouse->current_item_count = 0;
}

void add_item(Warehouse* warehouse, char* name, char* description, int quantity) {
    if (warehouse->current_item_count >= MAX_WAREHOUSE_SIZE) {
        printf("Error: Warehouse is full!\n");
        return;
    }

    Item item;
    strcpy(item.item_name, name);
    strcpy(item.item_description, description);
    item.quantity = quantity;

    warehouse->items[warehouse->current_item_count++] = item;
}

void print_warehouse_items(Warehouse* warehouse) {
    printf("Warehouse Items:\n");
    for (int i = 0; i < warehouse->current_item_count; i++) {
        printf("Item %d:\n", i+1);
        printf("Name: %s\n", warehouse->items[i].item_name);
        printf("Description: %s\n", warehouse->items[i].item_description);
        printf("Quantity: %d\n\n", warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initialize_warehouse(&warehouse);

    add_item(&warehouse, "Item 1", "This is item 1", 10);
    add_item(&warehouse, "Item 2", "This is item 2", 20);
    add_item(&warehouse, "Item 3", "This is item 3", 30);

    print_warehouse_items(&warehouse);

    return 0;
}