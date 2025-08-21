//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: standalone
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
    Item item[MAX_SIZE];
    int size;
} Warehouse;

void initWarehouse(Warehouse *warehouse) {
    warehouse->size = 0;
}

int addItem(Warehouse *warehouse, Item item) {
    if (warehouse->size == MAX_SIZE) {
        return -1;
    }

    warehouse->item[warehouse->size++] = item;

    return 0;
}

int removeItem(Warehouse *warehouse, int id) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        if (warehouse->item[i].id == id) {
            warehouse->size--;

            for (int j = i; j < warehouse->size; j++) {
                warehouse->item[j] = warehouse->item[j + 1];
            }

            return 0;
        }
    }

    return -1;
}

int updateItem(Warehouse *warehouse, int id, float price) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        if (warehouse->item[i].id == id) {
            warehouse->item[i].price = price;

            return 0;
        }
    }

    return -1;
}

void displayItems(Warehouse *warehouse) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", warehouse->item[i].id, warehouse->item[i].name, warehouse->item[i].quantity, warehouse->item[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    Item item1 = {1, "Item 1", 10, 5.00};
    Item item2 = {2, "Item 2", 20, 10.00};

    addItem(&warehouse, item1);
    addItem(&warehouse, item2);

    displayItems(&warehouse);

    updateItem(&warehouse, 1, 6.00);

    displayItems(&warehouse);

    removeItem(&warehouse, 1);

    displayItems(&warehouse);

    return 0;
}