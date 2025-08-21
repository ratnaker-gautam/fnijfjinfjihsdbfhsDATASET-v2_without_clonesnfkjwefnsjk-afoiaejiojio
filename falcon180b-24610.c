//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 1000

typedef struct {
    int id;
    char name[20];
    int quantity;
    float price;
} Item;

typedef struct {
    int size;
    int capacity;
    Item items[MAX_SIZE];
} Warehouse;

void initialize(Warehouse *warehouse) {
    warehouse->size = 0;
    warehouse->capacity = MAX_SIZE;
}

int is_full(Warehouse *warehouse) {
    return warehouse->size == warehouse->capacity;
}

int is_empty(Warehouse *warehouse) {
    return warehouse->size == 0;
}

void add_item(Warehouse *warehouse, Item item) {
    if (is_full(warehouse)) {
        printf("Warehouse is full. Cannot add item.\n");
        return;
    }

    warehouse->items[warehouse->size] = item;
    warehouse->size++;
}

void remove_item(Warehouse *warehouse, int id) {
    for (int i = 0; i < warehouse->size; i++) {
        if (warehouse->items[i].id == id) {
            warehouse->size--;
            for (int j = i; j < warehouse->size; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }
            break;
        }
    }
}

void display_items(Warehouse *warehouse) {
    if (is_empty(warehouse)) {
        printf("Warehouse is empty.\n");
        return;
    }

    printf("ID\tName\tQuantity\tPrice\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("%d\t%s\t%d\t%.2f\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initialize(&warehouse);

    add_item(&warehouse, (Item) {1, "Apple", 100, 0.50});
    add_item(&warehouse, (Item) {2, "Banana", 50, 0.25});
    add_item(&warehouse, (Item) {3, "Orange", 25, 0.75});

    display_items(&warehouse);

    remove_item(&warehouse, 1);

    display_items(&warehouse);

    return 0;
}