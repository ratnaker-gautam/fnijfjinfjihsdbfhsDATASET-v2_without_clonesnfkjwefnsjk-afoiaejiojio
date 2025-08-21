//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_NUM_ITEMS 1000

struct Item {
    char name[50];
    int quantity;
    float price;
};

struct Warehouse {
    struct Item items[MAX_NUM_ITEMS];
    int num_items;
};

void initializeWarehouse(struct Warehouse *warehouse) {
    warehouse->num_items = 0;
}

void addItem(struct Warehouse *warehouse, char *name, int quantity, float price) {
    if (warehouse->num_items >= MAX_NUM_ITEMS) {
        printf("Warehouse is full. Cannot add item.\n");
        return;
    }

    struct Item *item = &warehouse->items[warehouse->num_items];
    strcpy(item->name, name);
    item->quantity = quantity;
    item->price = price;
    warehouse->num_items++;
}

void removeItem(struct Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->num_items--;
            break;
        }
    }
}

void displayItems(struct Warehouse *warehouse) {
    printf("Items in warehouse:\n");
    int i;
    for (i = 0; i < warehouse->num_items; i++) {
        printf("%s - %d - $%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    struct Warehouse warehouse;
    initializeWarehouse(&warehouse);

    addItem(&warehouse, "Apples", 100, 0.50);
    addItem(&warehouse, "Bananas", 50, 0.25);
    addItem(&warehouse, "Oranges", 75, 0.75);

    displayItems(&warehouse);

    removeItem(&warehouse, "Apples");

    displayItems(&warehouse);

    return 0;
}