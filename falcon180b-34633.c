//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: shape shifting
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

Warehouse createWarehouse() {
    Warehouse w;
    w.size = 0;
    return w;
}

void addItem(Warehouse* w, Item i) {
    if (w->size == MAX_SIZE) {
        printf("Warehouse is full!\n");
        return;
    }
    w->item[w->size] = i;
    w->size++;
}

void removeItem(Warehouse* w, int id) {
    for (int i = 0; i < w->size; i++) {
        if (w->item[i].id == id) {
            for (int j = i; j < w->size - 1; j++) {
                w->item[j] = w->item[j + 1];
            }
            w->size--;
            break;
        }
    }
}

void displayItems(Warehouse w) {
    printf("ID\tName\tQuantity\tPrice\n");
    for (int i = 0; i < w.size; i++) {
        printf("%d\t%s\t%d\t%.2f\n", w.item[i].id, w.item[i].name, w.item[i].quantity, w.item[i].price);
    }
}

int main() {
    Warehouse w = createWarehouse();
    Item i1 = {1, "Apple", 10, 5.00};
    Item i2 = {2, "Banana", 20, 3.50};
    Item i3 = {3, "Orange", 30, 4.00};
    addItem(&w, i1);
    addItem(&w, i2);
    addItem(&w, i3);
    displayItems(w);
    removeItem(&w, 1);
    displayItems(w);
    return 0;
}