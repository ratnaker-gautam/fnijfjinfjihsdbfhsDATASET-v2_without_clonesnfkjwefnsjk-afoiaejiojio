//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int size;
} Warehouse;

void initWarehouse(Warehouse* warehouse) {
    warehouse->size = 0;
}

void addItem(Warehouse* warehouse, Item item) {
    if (warehouse->size >= MAX_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }
    warehouse->items[warehouse->size++] = item;
}

void removeItem(Warehouse* warehouse, int id) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (warehouse->items[i].id == id) {
            memmove(&warehouse->items[i], &warehouse->items[i+1], sizeof(Item) * (warehouse->size - i - 1));
            warehouse->size--;
            break;
        }
    }
}

void printWarehouse(Warehouse* warehouse) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        printf("%d. %s - %d units - $%.2f\n", warehouse->items[i].id, warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, (Item) {.id = 1,.name = "Apples",.quantity = 100,.price = 0.5 });
    addItem(&warehouse, (Item) {.id = 2,.name = "Oranges",.quantity = 50,.price = 0.8 });
    addItem(&warehouse, (Item) {.id = 3,.name = "Bananas",.quantity = 25,.price = 0.3 });

    printWarehouse(&warehouse);

    removeItem(&warehouse, 2);

    printWarehouse(&warehouse);

    return 0;
}