//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: invasive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct item {
    char name[100];
    int quantity;
    float price;
};

struct warehouse {
    struct item items[100];
    int num_items;
};

void add_item(struct warehouse *warehouse, struct item item) {
    warehouse->items[warehouse->num_items] = item;
    warehouse->num_items++;
}

void remove_item(struct warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i] = warehouse->items[warehouse->num_items - 1];
            warehouse->num_items--;
            break;
        }
    }
}

void print_warehouse(struct warehouse *warehouse) {
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        printf("Item: %s, Quantity: %d, Price: %.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    struct warehouse warehouse;
    warehouse.num_items = 0;

    struct item item1;
    strcpy(item1.name, "Apple");
    item1.quantity = 100;
    item1.price = 1.00;

    add_item(&warehouse, item1);

    struct item item2;
    strcpy(item2.name, "Orange");
    item2.quantity = 50;
    item2.price = 1.50;

    add_item(&warehouse, item2);

    print_warehouse(&warehouse);

    remove_item(&warehouse, "Apple");

    print_warehouse(&warehouse);

    return 0;
}