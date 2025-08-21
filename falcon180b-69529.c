//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float price;
    int quantity;
} Item;

void addItem(Item* items, int numItems, char* name, float price, int quantity) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[numItems].name, name);
    items[numItems].price = price;
    items[numItems].quantity = quantity;
    numItems++;
}

void removeItem(Item* items, int numItems, int index) {
    if (index < 0 || index >= numItems) {
        printf("Error: Invalid item index.\n");
        return;
    }

    for (int i = index; i < numItems - 1; i++) {
        strcpy(items[i].name, items[i + 1].name);
        items[i].price = items[i + 1].price;
        items[i].quantity = items[i + 1].quantity;
    }

    numItems--;
}

void displayItems(Item* items, int numItems) {
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void calculateTotalCost(Item* items, int numItems) {
    float totalCost = 0.0;

    for (int i = 0; i < numItems; i++) {
        totalCost += items[i].price * items[i].quantity;
    }

    printf("Total cost: $%.2f\n", totalCost);
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Laptop", 1000.00, 1);
    addItem(items, numItems, "Monitor", 200.00, 2);
    addItem(items, numItems, "Keyboard", 50.00, 1);

    displayItems(items, numItems);
    calculateTotalCost(items, numItems);

    removeItem(items, numItems, 1);

    displayItems(items, numItems);
    calculateTotalCost(items, numItems);

    return 0;
}