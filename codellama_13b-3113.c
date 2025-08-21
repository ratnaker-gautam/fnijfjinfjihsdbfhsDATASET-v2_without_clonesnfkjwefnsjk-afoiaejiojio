//Code Llama-13B DATASET v1.0 Category: Warehouse Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 30

struct Item {
    char name[MAX_NAME_LENGTH];
    int quantity;
};

struct Warehouse {
    struct Item items[MAX_ITEMS];
    int num_items;
};

void add_item(struct Warehouse* warehouse, char* name, int quantity) {
    struct Item* new_item = &warehouse->items[warehouse->num_items];
    strcpy(new_item->name, name);
    new_item->quantity = quantity;
    warehouse->num_items++;
}

void remove_item(struct Warehouse* warehouse, char* name) {
    for (int i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i] = warehouse->items[warehouse->num_items - 1];
            warehouse->num_items--;
            break;
        }
    }
}

int main() {
    struct Warehouse warehouse;
    warehouse.num_items = 0;

    add_item(&warehouse, "Apple", 10);
    add_item(&warehouse, "Banana", 5);
    add_item(&warehouse, "Orange", 20);

    printf("Warehouse contains:\n");
    for (int i = 0; i < warehouse.num_items; i++) {
        printf("%s: %d\n", warehouse.items[i].name, warehouse.items[i].quantity);
    }

    remove_item(&warehouse, "Apple");

    printf("Warehouse contains:\n");
    for (int i = 0; i < warehouse.num_items; i++) {
        printf("%s: %d\n", warehouse.items[i].name, warehouse.items[i].quantity);
    }

    return 0;
}