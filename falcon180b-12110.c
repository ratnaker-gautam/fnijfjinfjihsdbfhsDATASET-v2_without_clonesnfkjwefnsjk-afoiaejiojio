//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
    int quantity;
} Item;

void addItem(Item items[], int numItems, char name[], float price, int quantity) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Too many items.\n");
        return;
    }

    strcpy(items[numItems].name, name);
    items[numItems].price = price;
    items[numItems].quantity = quantity;
    numItems++;
}

void removeItem(Item items[], int numItems, int index) {
    if (index < 0 || index >= numItems) {
        printf("Error: Invalid item index.\n");
        return;
    }

    numItems--;
    for (int i = index; i < numItems; i++) {
        strcpy(items[i].name, items[i+1].name);
        items[i].price = items[i+1].price;
        items[i].quantity = items[i+1].quantity;
    }
}

void updateItem(Item items[], int numItems, int index, float price, int quantity) {
    if (index < 0 || index >= numItems) {
        printf("Error: Invalid item index.\n");
        return;
    }

    items[index].price = price;
    items[index].quantity = quantity;
}

void printItems(Item items[], int numItems) {
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Apple", 0.99, 5);
    addItem(items, numItems, "Banana", 0.49, 10);
    addItem(items, numItems, "Orange", 0.59, 3);

    printItems(items, numItems);

    removeItem(items, numItems, 2);

    printItems(items, numItems);

    updateItem(items, numItems, 0, 0.79, 7);

    printItems(items, numItems);

    return 0;
}