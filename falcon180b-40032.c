//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000
#define MAX_STR_LEN 50

typedef struct {
    int id;
    char name[MAX_STR_LEN];
    int quantity;
    float price;
} Item;

typedef struct {
    int capacity;
    int size;
    Item items[MAX_SIZE];
} Warehouse;

void initWarehouse(Warehouse* warehouse) {
    warehouse->capacity = MAX_SIZE;
    warehouse->size = 0;
    for (int i = 0; i < MAX_SIZE; i++) {
        warehouse->items[i].id = -1;
    }
}

int addItem(Warehouse* warehouse, Item item) {
    if (warehouse->size >= warehouse->capacity) {
        return -1;
    }
    warehouse->items[warehouse->size] = item;
    warehouse->size++;
    return 0;
}

int removeItem(Warehouse* warehouse, int id) {
    for (int i = 0; i < warehouse->size; i++) {
        if (warehouse->items[i].id == id) {
            warehouse->items[i].id = -1;
            warehouse->size--;
            return 0;
        }
    }
    return -1;
}

int updateItem(Warehouse* warehouse, int id, float price) {
    for (int i = 0; i < warehouse->size; i++) {
        if (warehouse->items[i].id == id) {
            warehouse->items[i].price = price;
            return 0;
        }
    }
    return -1;
}

void printWarehouse(Warehouse* warehouse) {
    printf("Warehouse:\n");
    printf("Capacity: %d\n", warehouse->capacity);
    printf("Size: %d\n", warehouse->size);
    printf("Items:\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("ID: %d\n", warehouse->items[i].id);
        printf("Name: %s\n", warehouse->items[i].name);
        printf("Quantity: %d\n", warehouse->items[i].quantity);
        printf("Price: $%.2f\n\n", warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    Item apple;
    strcpy(apple.name, "Apple");
    apple.quantity = 100;
    apple.price = 0.50;
    addItem(&warehouse, apple);

    Item orange;
    strcpy(orange.name, "Orange");
    orange.quantity = 200;
    orange.price = 0.75;
    addItem(&warehouse, orange);

    printWarehouse(&warehouse);

    updateItem(&warehouse, 1, 0.60);
    printWarehouse(&warehouse);

    removeItem(&warehouse, 1);
    printWarehouse(&warehouse);

    return 0;
}