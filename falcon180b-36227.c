//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 1000

typedef struct {
    char name[50];
    int quantity;
    int location;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int size;
} Warehouse;

void initialize(Warehouse *warehouse) {
    warehouse->size = 0;
}

void addItem(Warehouse *warehouse, char *name, int quantity, int location) {
    if (warehouse->size == MAX_SIZE) {
        printf("Error: Warehouse is full!\n");
        return;
    }
    strcpy(warehouse->items[warehouse->size].name, name);
    warehouse->items[warehouse->size].quantity = quantity;
    warehouse->items[warehouse->size].location = location;
    warehouse->size++;
}

void removeItem(Warehouse *warehouse, char *name) {
    int i;
    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->size--;
            memmove(&warehouse->items[i], &warehouse->items[i+1], (warehouse->size - i - 1) * sizeof(Item));
            break;
        }
    }
}

void display(Warehouse *warehouse) {
    printf("Warehouse Inventory:\n");
    printf("---------------------\n");
    printf("Name\t\tQuantity\tLocation\n");
    for (int i = 0; i < warehouse->size; i++) {
        printf("%s\t%d\t%d\n", warehouse->items[i].name, warehouse->items[i].quantity, warehouse->items[i].location);
    }
}

int main() {
    Warehouse warehouse;
    initialize(&warehouse);

    addItem(&warehouse, "Apples", 100, 1);
    addItem(&warehouse, "Oranges", 200, 2);
    addItem(&warehouse, "Bananas", 300, 3);
    display(&warehouse);

    removeItem(&warehouse, "Apples");
    display(&warehouse);

    return 0;
}