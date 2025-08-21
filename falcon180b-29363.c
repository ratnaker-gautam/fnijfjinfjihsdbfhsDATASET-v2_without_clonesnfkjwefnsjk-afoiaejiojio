//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float price;
    int quantity;
} Item;

void addItem(Item* items, int numItems, char* name, float price, int quantity) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strncpy(items[numItems].name, name, MAX_NAME_LENGTH);
    items[numItems].price = price;
    items[numItems].quantity = quantity;

    numItems++;
}

void printItems(Item* items, int numItems) {
    for (int i = 0; i < numItems; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void calculateTotal(Item* items, int numItems) {
    float total = 0;

    for (int i = 0; i < numItems; i++) {
        total += items[i].price * items[i].quantity;
    }

    printf("Total: $%.2f\n", total);
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Laptop", 1000, 1);
    addItem(items, numItems, "Phone", 500, 2);
    addItem(items, numItems, "Headphones", 100, 3);

    printItems(items, numItems);
    calculateTotal(items, numItems);

    return 0;
}