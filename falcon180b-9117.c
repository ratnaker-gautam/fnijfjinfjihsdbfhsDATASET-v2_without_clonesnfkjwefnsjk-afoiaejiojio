//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: curious
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

void addItem(Item items[], int size, char name[], int quantity, float price) {
    for (int i = 0; i < size; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity += quantity;
            return;
        }
    }
    strcpy(items[size].name, name);
    items[size].quantity = quantity;
    items[size].price = price;
    size++;
}

void displayItems(Item items[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%s - %d units - $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void removeItem(Item items[], int size, char name[]) {
    for (int i = 0; i < size; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = 0;
            return;
        }
    }
}

void updateItem(Item items[], int size, char name[], int quantity, float price) {
    for (int i = 0; i < size; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
}

int main() {
    Item warehouse[MAX_SIZE];
    int size = 0;

    addItem(warehouse, size, "Apples", 100, 0.50);
    addItem(warehouse, size, "Oranges", 50, 0.75);
    addItem(warehouse, size, "Bananas", 25, 0.25);

    displayItems(warehouse, size);

    removeItem(warehouse, size, "Oranges");

    displayItems(warehouse, size);

    updateItem(warehouse, size, "Bananas", 50, 0.50);

    displayItems(warehouse, size);

    return 0;
}