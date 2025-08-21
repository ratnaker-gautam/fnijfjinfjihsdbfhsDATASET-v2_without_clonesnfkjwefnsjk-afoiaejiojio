//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    char name[20];
    int quantity;
    float price;
} Item;

typedef struct {
    Item item[MAX_SIZE];
    int size;
} Warehouse;

void initializeWarehouse(Warehouse* w) {
    w->size = 0;
}

int isEmpty(Warehouse* w) {
    return w->size == 0;
}

int isFull(Warehouse* w) {
    return w->size == MAX_SIZE;
}

void addItem(Warehouse* w, Item i) {
    if (isFull(w)) {
        printf("Warehouse is full. Cannot add item.\n");
        return;
    }
    w->item[w->size++] = i;
}

void removeItem(Warehouse* w, char* name) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (strcmp(w->item[i].name, name) == 0) {
            w->size--;
            printf("Item removed successfully.\n");
            return;
        }
    }
    printf("Item not found in warehouse.\n");
}

void displayItems(Warehouse* w) {
    int i;
    for (i = 0; i < w->size; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: %.2f\n", w->item[i].name, w->item[i].quantity, w->item[i].price);
    }
}

int main() {
    Warehouse w;
    initializeWarehouse(&w);
    addItem(&w, (Item) {"Apple", 10, 1.00});
    addItem(&w, (Item) {"Banana", 5, 0.50});
    displayItems(&w);
    removeItem(&w, "Banana");
    displayItems(&w);
    return 0;
}