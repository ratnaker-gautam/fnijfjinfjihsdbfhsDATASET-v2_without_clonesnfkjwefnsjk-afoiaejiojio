//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>

struct Item {
    char name[50];
    int quantity;
    double price;
};

struct Warehouse {
    struct Item items[100];
    int numItems;
};

void addItem(struct Warehouse *warehouse, char *name, int quantity, double price) {
    warehouse->numItems++;
    strcpy(warehouse->items[warehouse->numItems - 1].name, name);
    warehouse->items[warehouse->numItems - 1].quantity = quantity;
    warehouse->items[warehouse->numItems - 1].price = price;
}

void updateQuantity(struct Warehouse *warehouse, char *name, int quantity) {
    for (int i = 0; i < warehouse->numItems; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->items[i].quantity = quantity;
            break;
        }
    }
}

void printInventory(struct Warehouse *warehouse) {
    for (int i = 0; i < warehouse->numItems; i++) {
        printf("%s: %d, $%.2lf\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    struct Warehouse warehouse;
    warehouse.numItems = 0;

    addItem(&warehouse, "Apple", 10, 1.20);
    addItem(&warehouse, "Banana", 5, 0.80);
    addItem(&warehouse, "Orange", 7, 0.90);

    updateQuantity(&warehouse, "Banana", 12);

    printInventory(&warehouse);

    return 0;
}