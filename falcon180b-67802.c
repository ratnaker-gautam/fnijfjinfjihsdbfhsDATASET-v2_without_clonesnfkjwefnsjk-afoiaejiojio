//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int size;
} Warehouse;

void initializeWarehouse(Warehouse* warehouse) {
    warehouse->size = 0;
}

void addItem(Warehouse* warehouse, Item item) {
    if (warehouse->size == MAX_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }

    warehouse->items[warehouse->size] = item;
    warehouse->size++;
}

void displayItems(Warehouse* warehouse) {
    printf("ID\tName\tQuantity\tPrice\n");

    for (int i = 0; i < warehouse->size; i++) {
        printf("%d\t%s\t%d\t%.2f\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

void updateItem(Warehouse* warehouse, int id, int quantity) {
    for (int i = 0; i < warehouse->size; i++) {
        if (warehouse->items[i].id == id) {
            warehouse->items[i].quantity += quantity;
            printf("Item %d quantity updated to %d\n", id, warehouse->items[i].quantity);
            break;
        }
    }
}

void removeItem(Warehouse* warehouse, int id) {
    for (int i = 0; i < warehouse->size; i++) {
        if (warehouse->items[i].id == id) {
            for (int j = i; j < warehouse->size - 1; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }

            warehouse->size--;
            printf("Item %d removed from the warehouse\n", id);
            break;
        }
    }
}

int main() {
    Warehouse warehouse;
    initializeWarehouse(&warehouse);

    Item item1 = {1, "Apple", 100, 0.5};
    addItem(&warehouse, item1);

    Item item2 = {2, "Banana", 200, 0.3};
    addItem(&warehouse, item2);

    displayItems(&warehouse);

    updateItem(&warehouse, 1, 50);
    displayItems(&warehouse);

    removeItem(&warehouse, 2);
    displayItems(&warehouse);

    return 0;
}