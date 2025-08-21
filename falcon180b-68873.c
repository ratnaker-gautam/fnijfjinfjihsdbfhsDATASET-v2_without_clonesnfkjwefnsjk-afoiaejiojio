//Falcon-180B DATASET v1.0 Category: Warehouse Management System ; Style: Ada Lovelace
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

void addItem(Item items[], int size, char* name, int quantity, float price) {
    int i = 0;
    while (i < size && strcmp(items[i].name, name)!= 0) {
        i++;
    }
    if (i == size) {
        printf("Item not found.\n");
        return;
    }
    items[i].quantity += quantity;
}

void removeItem(Item items[], int size, char* name, int quantity) {
    int i = 0;
    while (i < size && strcmp(items[i].name, name)!= 0) {
        i++;
    }
    if (i == size) {
        printf("Item not found.\n");
        return;
    }
    if (items[i].quantity < quantity) {
        printf("Not enough items in stock.\n");
        return;
    }
    items[i].quantity -= quantity;
}

void displayItems(Item items[], int size) {
    printf("Item\tQuantity\tPrice\n");
    for (int i = 0; i < size; i++) {
        printf("%s\t%d\t%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item warehouse[MAX_SIZE];
    int size = 0;

    addItem(warehouse, size, "Apples", 10, 1.00);
    addItem(warehouse, size, "Oranges", 5, 0.50);
    addItem(warehouse, size, "Bananas", 20, 0.25);

    displayItems(warehouse, size);

    removeItem(warehouse, size, "Apples", 5);

    displayItems(warehouse, size);

    return 0;
}