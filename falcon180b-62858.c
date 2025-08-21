//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    double price;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int num_items;
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
    warehouse->num_items = 0;
}

int add_item(Warehouse *warehouse, char *name, int quantity, double price) {
    if (warehouse->num_items >= MAX_SIZE) {
        return -1;
    }

    strcpy(warehouse->items[warehouse->num_items].name, name);
    warehouse->items[warehouse->num_items].quantity = quantity;
    warehouse->items[warehouse->num_items].price = price;

    warehouse->num_items++;

    return 0;
}

int remove_item(Warehouse *warehouse, int index) {
    if (index >= warehouse->num_items || index < 0) {
        return -1;
    }

    warehouse->num_items--;

    for (int i = index; i < warehouse->num_items; i++) {
        warehouse->items[i] = warehouse->items[i+1];
    }

    return 0;
}

void print_inventory(Warehouse *warehouse) {
    printf("Inventory:\n");
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: $%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_item(&warehouse, "Apples", 50, 0.99);
    add_item(&warehouse, "Oranges", 30, 1.29);
    add_item(&warehouse, "Bananas", 100, 0.49);

    print_inventory(&warehouse);

    remove_item(&warehouse, 1);

    print_inventory(&warehouse);

    return 0;
}