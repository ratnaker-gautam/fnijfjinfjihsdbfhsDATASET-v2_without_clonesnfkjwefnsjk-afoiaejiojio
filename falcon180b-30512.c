//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_STR_SIZE 100

typedef struct {
    int id;
    char name[MAX_STR_SIZE];
    int quantity;
    float price;
} Item;

typedef struct {
    int num_items;
    Item items[MAX_SIZE];
} Warehouse;

void init_warehouse(Warehouse* warehouse) {
    warehouse->num_items = 0;
}

void add_item(Warehouse* warehouse, int id, char* name, int quantity, float price) {
    if (warehouse->num_items >= MAX_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Item item;
    strncpy(item.name, name, MAX_STR_SIZE);
    item.id = id;
    item.quantity = quantity;
    item.price = price;

    warehouse->items[warehouse->num_items++] = item;
}

void remove_item(Warehouse* warehouse, int id) {
    for (int i = 0; i < warehouse->num_items; i++) {
        if (warehouse->items[i].id == id) {
            memmove(&warehouse->items[i], &warehouse->items[i + 1], (warehouse->num_items - i - 1) * sizeof(Item));
            warehouse->num_items--;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void print_items(Warehouse* warehouse) {
    if (warehouse->num_items == 0) {
        printf("Warehouse is empty.\n");
        return;
    }

    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%d - %s (%d items, $%.2f)\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;
    init_warehouse(&warehouse);

    add_item(&warehouse, 1, "Apples", 100, 0.99);
    add_item(&warehouse, 2, "Oranges", 50, 1.49);
    add_item(&warehouse, 3, "Bananas", 25, 0.79);

    print_items(&warehouse);

    remove_item(&warehouse, 2);

    print_items(&warehouse);

    return 0;
}