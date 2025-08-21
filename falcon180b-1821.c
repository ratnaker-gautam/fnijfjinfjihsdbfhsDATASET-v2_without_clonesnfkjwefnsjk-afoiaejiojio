//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 50
#define MAX_ITEM_QUANTITY 1000

typedef struct {
    char name[MAX_ITEM_NAME_LENGTH];
    int quantity;
    int location;
} Item;

typedef struct {
    Item items[MAX_WAREHOUSE_SIZE];
    int numItems;
} Warehouse;

Warehouse createWarehouse() {
    Warehouse w;
    w.numItems = 0;
    return w;
}

void addItem(Warehouse* w, char* name, int quantity) {
    Item item;
    strcpy(item.name, name);
    item.quantity = quantity;
    item.location = w->numItems;
    w->items[w->numItems] = item;
    w->numItems++;
}

void removeItem(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].name, name) == 0) {
            w->items[i].quantity = 0;
            w->items[i].location = -1;
            w->numItems--;
            return;
        }
    }
}

void moveItem(Warehouse* w, char* name, int from, int to) {
    int i;
    for (i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].name, name) == 0 && w->items[i].location == from) {
            w->items[i].location = to;
            return;
        }
    }
}

void displayItems(Warehouse w) {
    int i;
    for (i = 0; i < w.numItems; i++) {
        printf("%s - Quantity: %d - Location: %d\n", w.items[i].name, w.items[i].quantity, w.items[i].location);
    }
}

int main() {
    Warehouse myWarehouse = createWarehouse();
    addItem(&myWarehouse, "Apples", 100);
    addItem(&myWarehouse, "Oranges", 50);
    addItem(&myWarehouse, "Bananas", 25);
    displayItems(myWarehouse);
    removeItem(&myWarehouse, "Bananas");
    displayItems(myWarehouse);
    moveItem(&myWarehouse, "Apples", 0, 1);
    displayItems(myWarehouse);
    return 0;
}