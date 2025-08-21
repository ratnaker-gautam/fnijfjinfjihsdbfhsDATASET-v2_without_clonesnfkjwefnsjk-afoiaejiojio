//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: puzzling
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
    int count;
} Warehouse;

// Function to initialize the warehouse
void initWarehouse(Warehouse *w) {
    w->count = 0;
}

// Function to add an item to the warehouse
void addItem(Warehouse *w, Item i) {
    if (w->count == MAX_SIZE) {
        printf("Warehouse is full. Cannot add more items.\n");
        return;
    }
    w->item[w->count++] = i;
}

// Function to display the contents of the warehouse
void displayWarehouse(Warehouse w) {
    printf("ID\tName\tQuantity\tPrice\n");
    for (int i = 0; i < w.count; i++) {
        printf("%d\t%s\t%d\t%.2f\n", w.item[i].id, w.item[i].name, w.item[i].quantity, w.item[i].price);
    }
}

int main() {
    Warehouse w;
    initWarehouse(&w);

    addItem(&w, (Item){1, "Apples", 100, 0.50});
    addItem(&w, (Item){2, "Oranges", 200, 0.75});
    addItem(&w, (Item){3, "Bananas", 300, 0.25});

    displayWarehouse(w);

    return 0;
}