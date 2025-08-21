//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_SIZE 100

typedef struct {
    int id;
    char name[30];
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

void addItem(Warehouse* w, Item i) {
    if (w->size >= MAX_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }
    w->items[w->size++] = i;
}

void removeItem(Warehouse* w, int id) {
    int i;
    for (i = 0; i < w->size; i++) {
        if (w->items[i].id == id) {
            w->size--;
            for (int j = i; j < w->size; j++) {
                w->items[j] = w->items[j + 1];
            }
            printf("Item removed successfully!\n");
            return;
        }
    }
    printf("Item not found!\n");
}

void displayWarehouse(Warehouse* w) {
    if (w->size == 0) {
        printf("Warehouse is empty!\n");
        return;
    }
    printf("ID\tName\tQuantity\tPrice\n");
    for (int i = 0; i < w->size; i++) {
        printf("%d\t%s\t%d\t%.2f\n", w->items[i].id, w->items[i].name, w->items[i].quantity, w->items[i].price);
    }
}

int main() {
    Warehouse w;
    initWarehouse(&w);
    addItem(&w, (Item) {1, "Apple", 10, 1.50});
    addItem(&w, (Item) {2, "Banana", 5, 2.00});
    addItem(&w, (Item) {3, "Orange", 15, 1.00});
    displayWarehouse(&w);
    removeItem(&w, 1);
    displayWarehouse(&w);
    return 0;
}