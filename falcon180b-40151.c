//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: excited
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[50];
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
        printf("Warehouse is full!\n");
        return;
    }
    w->item[w->size] = i;
    w->size++;
}

void removeItem(Warehouse* w, int id) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (w->item[i].id == id) {
            w->item[i] = w->item[w->size - 1];
            w->size--;
            return;
        }
    }
    printf("Item not found.\n");
}

void displayItems(Warehouse* w) {
    int i;
    for (i = 0; i < w->size; i++) {
        printf("ID: %d, Name: %s, Quantity: %d, Price: %.2f\n", w->item[i].id, w->item[i].name, w->item[i].quantity, w->item[i].price);
    }
}

int main() {
    Warehouse w;
    initializeWarehouse(&w);

    addItem(&w, (Item) {1, "Apple", 10, 1.50});
    addItem(&w, (Item) {2, "Banana", 5, 2.00});
    addItem(&w, (Item) {3, "Cherry", 20, 3.00});

    displayItems(&w);

    removeItem(&w, 2);

    displayItems(&w);

    return 0;
}