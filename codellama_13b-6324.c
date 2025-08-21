//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 25
#define MAX_DESCRIPTION_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    char description[MAX_DESCRIPTION_LENGTH];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_ITEMS];
    int num_items;
} Warehouse;

void add_item(Warehouse *warehouse, const char *name, const char *description, int quantity) {
    Item item;
    strcpy(item.name, name);
    strcpy(item.description, description);
    item.quantity = quantity;
    warehouse->items[warehouse->num_items] = item;
    warehouse->num_items++;
}

void print_item(Item item) {
    printf("Name: %s\n", item.name);
    printf("Description: %s\n", item.description);
    printf("Quantity: %d\n", item.quantity);
}

void print_warehouse(Warehouse warehouse) {
    for (int i = 0; i < warehouse.num_items; i++) {
        print_item(warehouse.items[i]);
        printf("\n");
    }
}

int main() {
    Warehouse warehouse;
    warehouse.num_items = 0;

    add_item(&warehouse, "Item 1", "This is item 1", 10);
    add_item(&warehouse, "Item 2", "This is item 2", 20);
    add_item(&warehouse, "Item 3", "This is item 3", 30);

    print_warehouse(warehouse);

    return 0;
}