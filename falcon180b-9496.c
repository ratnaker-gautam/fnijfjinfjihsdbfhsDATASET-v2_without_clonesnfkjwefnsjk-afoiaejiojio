//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000

typedef struct {
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int size;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->size = 0;
}

void addItem(Warehouse *warehouse, Item item) {
    if (warehouse->size == MAX_WAREHOUSE_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    warehouse->items[warehouse->size] = item;
    warehouse->size++;
}

void removeItem(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->size--;
            memmove(&warehouse->items[i], &warehouse->items[i+1], sizeof(Item) * (warehouse->size - i - 1));
            break;
        }
    }
}

void displayItems(Warehouse *warehouse) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        printf("%s - %d units - $%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);
    addItem(&warehouse, (Item) {"Apples", 100, 0.50});
    addItem(&warehouse, (Item) {"Oranges", 50, 0.75});
    displayItems(&warehouse);
    removeItem(&warehouse, "Apples");
    displayItems(&warehouse);
    return 0;
}