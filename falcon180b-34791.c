//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: genious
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

void initWarehouse(Warehouse* w) {
    w->size = 0;
}

int addItem(Warehouse* w, char* name, int quantity, float price) {
    if (w->size >= MAX_SIZE) {
        printf("Warehouse is full.\n");
        return -1;
    }

    strcpy(w->items[w->size].name, name);
    w->items[w->size].quantity = quantity;
    w->items[w->size].price = price;

    w->size++;

    return 0;
}

int removeItem(Warehouse* w, char* name) {
    int i;

    for (i = 0; i < w->size; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->size--;
            return 0;
        }
    }

    printf("Item not found.\n");
    return -1;
}

int updateItem(Warehouse* w, char* name, int quantity, float price) {
    int i;

    for (i = 0; i < w->size; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].quantity = quantity;
            w->items[i].price = price;

            return 0;
        }
    }

    printf("Item not found.\n");
    return -1;
}

void displayItems(Warehouse* w) {
    int i;

    for (i = 0; i < w->size; i++) {
        printf("%s - %d units - $%.2f\n", w->items[i].name, w->items[i].quantity, w->items[i].price);
    }
}

int main() {
    Warehouse w;
    initWarehouse(&w);

    addItem(&w, "Apples", 100, 0.50);
    addItem(&w, "Oranges", 50, 0.75);
    addItem(&w, "Bananas", 25, 0.25);

    displayItems(&w);

    removeItem(&w, "Oranges");

    displayItems(&w);

    updateItem(&w, "Apples", 75, 0.60);

    displayItems(&w);

    return 0;
}