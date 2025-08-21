//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

struct Item {
    char name[50];
    int quantity;
    float price;
};

struct Warehouse {
    struct Item items[MAX_SIZE];
    int count;
};

void addItem(struct Warehouse *warehouse, char *name, int quantity, float price) {
    if (warehouse->count >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }

    strcpy(warehouse->items[warehouse->count].name, name);
    warehouse->items[warehouse->count].quantity = quantity;
    warehouse->items[warehouse->count].price = price;

    warehouse->count++;
}

void removeItem(struct Warehouse *warehouse, char *name) {
    int i;

    for (i = 0; i < warehouse->count; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->count--;

            for (int j = i; j < warehouse->count; j++) {
                warehouse->items[j] = warehouse->items[j + 1];
            }

            break;
        }
    }
}

void displayItems(struct Warehouse *warehouse) {
    printf("Name\tQuantity\tPrice\n");

    for (int i = 0; i < warehouse->count; i++) {
        printf("%s\t%d\t%.2f\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].price);
    }
}

int main() {
    struct Warehouse warehouse;
    warehouse.count = 0;

    addItem(&warehouse, "Apple", 10, 1.00);
    addItem(&warehouse, "Banana", 5, 0.50);
    addItem(&warehouse, "Orange", 20, 0.75);

    displayItems(&warehouse);

    removeItem(&warehouse, "Banana");

    displayItems(&warehouse);

    return 0;
}