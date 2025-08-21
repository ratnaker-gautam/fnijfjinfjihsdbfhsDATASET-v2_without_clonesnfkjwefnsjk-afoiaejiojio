//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_WAREHOUSE_SIZE 1000
#define MAX_ITEM_NAME_LENGTH 100
#define MAX_ITEM_QUANTITY 1000

typedef struct {
    char itemName[MAX_ITEM_NAME_LENGTH];
    int itemQuantity;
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

void addItem(Warehouse* w, const char* name, int quantity) {
    if (w->numItems >= MAX_WAREHOUSE_SIZE) {
        printf("Sorry, the warehouse is full!\n");
        return;
    }
    Item i;
    strcpy(i.itemName, name);
    i.itemQuantity = quantity;
    w->items[w->numItems++] = i;
}

void removeItem(Warehouse* w, const char* name) {
    for (int i = 0; i < w->numItems; i++) {
        if (strcmp(w->items[i].itemName, name) == 0) {
            w->numItems--;
            for (int j = i; j < w->numItems; j++) {
                w->items[j] = w->items[j+1];
            }
            break;
        }
    }
}

void printItems(Warehouse w) {
    printf("Warehouse inventory:\n");
    for (int i = 0; i < w.numItems; i++) {
        printf("- %s (%d)\n", w.items[i].itemName, w.items[i].itemQuantity);
    }
}

int main() {
    Warehouse w = createWarehouse();
    addItem(&w, "Apples", 500);
    addItem(&w, "Oranges", 300);
    addItem(&w, "Bananas", 200);
    printItems(w);
    removeItem(&w, "Apples");
    printItems(w);
    return 0;
}