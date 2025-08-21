//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

typedef struct {
    int id;
    char name[100];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int size;
} Warehouse;

void initializeWarehouse(Warehouse *warehouse) {
    warehouse->size = 0;
}

void addItem(Warehouse *warehouse, Item item) {
    if (warehouse->size >= MAX_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }
    warehouse->items[warehouse->size++] = item;
}

void removeItem(Warehouse *warehouse, int id) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (warehouse->items[i].id == id) {
            warehouse->size--;
            break;
        }
    }
}

void displayItems(Warehouse *warehouse) {
    int i;
    printf("ID\tName\tQuantity\n");
    for (i = 0; i < warehouse->size; i++) {
        printf("%d\t%s\t%d\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);
    addItem(&warehouse, (Item) { 1, "Apple", 100 });
    addItem(&warehouse, (Item) { 2, "Banana", 200 });
    addItem(&warehouse, (Item) { 3, "Orange", 300 });
    displayItems(&warehouse);
    removeItem(&warehouse, 1);
    displayItems(&warehouse);
    return 0;
}