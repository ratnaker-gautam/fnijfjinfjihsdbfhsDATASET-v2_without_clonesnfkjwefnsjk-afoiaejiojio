//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    int quantity;
    float price;
} item_t;

typedef struct {
    item_t items[MAX_ITEMS];
    int num_items;
} warehouse_t;

warehouse_t warehouse;

void init_warehouse() {
    warehouse.num_items = 0;
}

void add_item(char *name, int quantity, float price) {
    if (warehouse.num_items >= MAX_ITEMS) {
        printf("Warehouse is full!\n");
        return;
    }

    strcpy(warehouse.items[warehouse.num_items].name, name);
    warehouse.items[warehouse.num_items].quantity = quantity;
    warehouse.items[warehouse.num_items].price = price;
    warehouse.num_items++;
}

void remove_item(char *name) {
    int i;

    for (i = 0; i < warehouse.num_items; i++) {
        if (strcmp(warehouse.items[i].name, name) == 0) {
            break;
        }
    }

    if (i == warehouse.num_items) {
        printf("Item not found!\n");
        return;
    }

    for (; i < warehouse.num_items - 1; i++) {
        warehouse.items[i] = warehouse.items[i + 1];
    }

    warehouse.num_items--;
}

void print_warehouse() {
    int i;

    for (i = 0; i < warehouse.num_items; i++) {
        printf("%s %d %.2f\n", warehouse.items[i].name, warehouse.items[i].quantity, warehouse.items[i].price);
    }
}

int main() {
    init_warehouse();

    add_item("Apple", 10, 1.0);
    add_item("Orange", 20, 2.0);
    add_item("Banana", 30, 3.0);

    print_warehouse();

    remove_item("Orange");

    print_warehouse();

    return 0;
}