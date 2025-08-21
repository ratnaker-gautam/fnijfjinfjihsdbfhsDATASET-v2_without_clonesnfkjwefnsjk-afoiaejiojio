//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_SIZE 100

typedef struct {
    char name[MAX_SIZE];
    int quantity;
    float price;
} Item;

void addItem(Item items[], int size, char name[], int quantity, float price) {
    if (size >= MAX_SIZE) {
        printf("Error: Warehouse is full.\n");
        return;
    }

    strcpy(items[size].name, name);
    items[size].quantity = quantity;
    items[size].price = price;

    printf("Item added: %s\n", name);
}

void removeItem(Item items[], int size, char name[]) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Item removed: %s\n", name);
            memmove(&items[i], &items[i+1], (size - i - 1) * sizeof(Item));
            size--;
            break;
        }
    }
}

void updateItem(Item items[], int size, char name[], int quantity, float price) {
    int i;

    for (i = 0; i < size; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            items[i].price = price;

            printf("Item updated: %s\n", name);
            break;
        }
    }
}

void displayItems(Item items[], int size) {
    int i;

    for (i = 0; i < size; i++) {
        printf("Name: %s\nQuantity: %d\nPrice: %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item warehouse[MAX_SIZE];
    int size = 0;

    addItem(warehouse, size, "Apple", 10, 1.00);
    addItem(warehouse, size, "Banana", 5, 0.50);
    addItem(warehouse, size, "Orange", 20, 0.75);

    displayItems(warehouse, size);

    removeItem(warehouse, size, "Banana");

    displayItems(warehouse, size);

    updateItem(warehouse, size, "Apple", 15, 1.25);

    displayItems(warehouse, size);

    return 0;
}