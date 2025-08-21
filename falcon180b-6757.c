//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100
#define MAX_NAME 20
#define MAX_QUANTITY 10

typedef struct {
    char name[MAX_NAME];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int size;
} Warehouse;

void initWarehouse(Warehouse* warehouse) {
    warehouse->size = 0;
}

void addItem(Warehouse* warehouse, Item item) {
    if (warehouse->size == MAX_SIZE) {
        printf("Warehouse is full.\n");
        return;
    }
    strcpy(warehouse->items[warehouse->size].name, item.name);
    warehouse->items[warehouse->size].quantity = item.quantity;
    warehouse->size++;
}

void removeItem(Warehouse* warehouse, char* name) {
    for (int i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->size--;
            for (int j = i; j < warehouse->size; j++) {
                strcpy(warehouse->items[j].name, warehouse->items[j+1].name);
                warehouse->items[j].quantity = warehouse->items[j+1].quantity;
            }
            return;
        }
    }
    printf("Item not found.\n");
}

void displayItems(Warehouse* warehouse) {
    printf("Items in the warehouse:\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("%s - %d\n", warehouse->items[i].name, warehouse->items[i].quantity);
    }
}

int main() {
    Warehouse warehouse;
    initWarehouse(&warehouse);

    addItem(&warehouse, (Item) {"Apples", 100});
    addItem(&warehouse, (Item) {"Oranges", 200});
    addItem(&warehouse, (Item) {"Bananas", 300});

    displayItems(&warehouse);

    removeItem(&warehouse, "Apples");

    displayItems(&warehouse);

    return 0;
}