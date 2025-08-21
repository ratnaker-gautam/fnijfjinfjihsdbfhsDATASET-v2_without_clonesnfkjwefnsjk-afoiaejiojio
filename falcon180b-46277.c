//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int num_items;
} Warehouse;

void init_warehouse(Warehouse *warehouse) {
    warehouse->num_items = 0;
}

void add_item(Warehouse *warehouse, char *name, int quantity, float price) {
    if (warehouse->num_items >= MAX_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    strcpy(warehouse->items[warehouse->num_items].name, name);
    warehouse->items[warehouse->num_items].quantity = quantity;
    warehouse->items[warehouse->num_items].price = price;

    warehouse->num_items++;
}

void remove_item(Warehouse *warehouse, char *name) {
    int i;

    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->num_items--;

            if (i < warehouse->num_items) {
                strcpy(warehouse->items[i].name, warehouse->items[warehouse->num_items].name);
                warehouse->items[i].quantity = warehouse->items[warehouse->num_items].quantity;
                warehouse->items[i].price = warehouse->items[warehouse->num_items].price;
            }

            break;
        }
    }
}

void display_warehouse(Warehouse *warehouse) {
    int i;

    for (i = 0; i < warehouse->num_items; i++) {
        printf("%s - %d units - $%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;

    init_warehouse(&warehouse);

    add_item(&warehouse, "Apples", 100, 0.50);
    add_item(&warehouse, "Oranges", 200, 0.75);
    add_item(&warehouse, "Bananas", 300, 0.25);

    display_warehouse(&warehouse);

    remove_item(&warehouse, "Apples");

    display_warehouse(&warehouse);

    return 0;
}