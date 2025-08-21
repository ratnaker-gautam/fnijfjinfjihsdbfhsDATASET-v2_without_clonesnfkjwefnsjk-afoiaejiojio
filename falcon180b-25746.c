//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100
#define MAX_WAREHOUSE_SIZE 1000

typedef struct {
    int id;
    char name[50];
    int quantity;
    float price;
} Item;

typedef struct {
    int size;
    int capacity;
    Item items[MAX_ITEMS];
} Warehouse;

void initializeWarehouse(Warehouse* w) {
    w->size = 0;
    w->capacity = MAX_WAREHOUSE_SIZE;
}

int addItem(Warehouse* w, Item* i) {
    if (w->size >= w->capacity) {
        return -1;
    }
    w->items[w->size++] = *i;
    return 0;
}

int removeItem(Warehouse* w, int id) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (w->items[i].id == id) {
            w->size--;
            return 0;
        }
    }
    return -1;
}

int updateItemQuantity(Warehouse* w, int id, int quantity) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (w->items[i].id == id) {
            w->items[i].quantity = quantity;
            return 0;
        }
    }
    return -1;
}

int getItemQuantity(Warehouse* w, int id) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (w->items[i].id == id) {
            return w->items[i].quantity;
        }
    }
    return -1;
}

int main() {
    Warehouse w;
    initializeWarehouse(&w);

    Item i1 = {1, "Laptop", 10, 1000.00};
    Item i2 = {2, "Monitor", 5, 500.00};

    addItem(&w, &i1);
    addItem(&w, &i2);

    printf("Item 1 quantity: %d\n", getItemQuantity(&w, 1));

    updateItemQuantity(&w, 1, 15);

    printf("Item 1 quantity after update: %d\n", getItemQuantity(&w, 1));

    removeItem(&w, 2);

    printf("Item 2 removed successfully!\n");

    return 0;
}