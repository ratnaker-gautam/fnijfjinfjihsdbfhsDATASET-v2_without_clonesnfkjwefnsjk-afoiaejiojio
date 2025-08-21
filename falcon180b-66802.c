//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[MAX_SIZE];
    int quantity;
} Item;

typedef struct {
    Item items[MAX_SIZE];
    int numItems;
} Warehouse;

void initWarehouse(Warehouse* w) {
    w->numItems = 0;
}

void addItem(Warehouse* w, int id, char* name, int quantity) {
    if (w->numItems >= MAX_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    Item newItem;
    newItem.id = id;
    strcpy(newItem.name, name);
    newItem.quantity = quantity;

    w->items[w->numItems++] = newItem;
}

void removeItem(Warehouse* w, int id) {
    for (int i = 0; i < w->numItems; i++) {
        if (w->items[i].id == id) {
            w->numItems--;
            for (int j = i; j < w->numItems; j++) {
                w->items[j] = w->items[j+1];
            }
            break;
        }
    }
}

void printItems(Warehouse* w) {
    printf("ID\tName\tQuantity\n");
    for (int i = 0; i < w->numItems; i++) {
        printf("%d\t%s\t%d\n", w->items[i].id, w->items[i].name, w->items[i].quantity);
    }
}

int main() {
    Warehouse w;
    initWarehouse(&w);

    addItem(&w, 1, "Apples", 100);
    addItem(&w, 2, "Oranges", 200);
    addItem(&w, 3, "Bananas", 50);

    printItems(&w);

    removeItem(&w, 2);

    printItems(&w);

    return 0;
}