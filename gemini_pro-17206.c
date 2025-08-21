//GEMINI-pro DATASET v1.0 Category: Warehouse Management System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct Item {
    char name[50];
    int quantity;
    float price;
};

struct Warehouse {
    struct Item items[100];
    int num_items;
};

void add_item(struct Warehouse *warehouse, char *name, int quantity, float price) {
    strcpy(warehouse->items[warehouse->num_items].name, name);
    warehouse->items[warehouse->num_items].quantity = quantity;
    warehouse->items[warehouse->num_items].price = price;
    warehouse->num_items++;
}

void remove_item(struct Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->num_items--;
            for (int j = i; j < warehouse->num_items; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            break;
        }
    }
}

void print_warehouse(struct Warehouse *warehouse) {
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%s %d %.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    struct Warehouse warehouse;
    warehouse.num_items = 0;

    add_item(&warehouse, "Apple", 10, 1.0);
    add_item(&warehouse, "Orange", 20, 2.0);
    add_item(&warehouse, "Banana", 30, 3.0);

    print_warehouse(&warehouse);

    remove_item(&warehouse, "Orange");

    print_warehouse(&warehouse);

    return 0;
}