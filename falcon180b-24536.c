//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

struct Item {
    char name[50];
    int quantity;
    float price;
};

struct Warehouse {
    struct Item items[MAX_ITEMS];
    int num_items;
};

void init_warehouse(struct Warehouse *warehouse) {
    warehouse->num_items = 0;
}

void add_item(struct Warehouse *warehouse, struct Item item) {
    if (warehouse->num_items >= MAX_ITEMS) {
        printf("Warehouse is full!\n");
        return;
    }

    strcpy(warehouse->items[warehouse->num_items].name, item.name);
    warehouse->items[warehouse->num_items].quantity = item.quantity;
    warehouse->items[warehouse->num_items].price = item.price;

    warehouse->num_items++;
}

void display_items(struct Warehouse *warehouse) {
    printf("Items in the warehouse:\n");
    for (int i = 0; i < warehouse->num_items; i++) {
        printf("%s - %d units - $%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    struct Warehouse warehouse;
    init_warehouse(&warehouse);

    add_item(&warehouse, (struct Item) {.name = "Apples",.quantity = 100,.price = 0.50 });
    add_item(&warehouse, (struct Item) {.name = "Oranges",.quantity = 200,.price = 0.75 });
    add_item(&warehouse, (struct Item) {.name = "Bananas",.quantity = 300,.price = 0.25 });

    display_items(&warehouse);

    return 0;
}