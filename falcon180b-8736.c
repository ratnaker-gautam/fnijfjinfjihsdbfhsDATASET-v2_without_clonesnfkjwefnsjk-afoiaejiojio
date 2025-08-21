//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int size;
} Warehouse;

void initialize(Warehouse* warehouse) {
    warehouse->size = 0;
}

void addItem(Warehouse* warehouse, char* name, int quantity, float price) {
    if (warehouse->size >= MAX_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }

    strcpy(warehouse->items[warehouse->size].name, name);
    warehouse->items[warehouse->size].quantity = quantity;
    warehouse->items[warehouse->size].price = price;

    warehouse->size++;
}

void removeItem(Warehouse* warehouse, char* name) {
    int i;

    for (i = 0; i < warehouse->size; i++) {
        if (strcmp(warehouse->items[i].name, name) == 0) {
            warehouse->size--;

            for (int j = i; j < warehouse->size; j++) {
                strcpy(warehouse->items[j].name, warehouse->items[j + 1].name);
                warehouse->items[j].quantity = warehouse->items[j + 1].quantity;
                warehouse->items[j].price = warehouse->items[j + 1].price;
            }

            return;
        }
    }

    printf("Item not found!\n");
}

void display(Warehouse* warehouse) {
    printf("Warehouse Contents:\n");

    for (int i = 0; i < warehouse->size; i++) {
        printf("Name: %s\n", warehouse->items[i].name);
        printf("Quantity: %d\n", warehouse->items[i].quantity);
        printf("Price: $%.2f\n\n", warehouse->items[i].price);
    }
}

int main() {
    Warehouse warehouse;
    initialize(&warehouse);

    addItem(&warehouse, "Apples", 100, 0.50);
    addItem(&warehouse, "Bananas", 50, 0.25);
    addItem(&warehouse, "Oranges", 75, 0.75);

    display(&warehouse);

    removeItem(&warehouse, "Bananas");

    display(&warehouse);

    return 0;
}