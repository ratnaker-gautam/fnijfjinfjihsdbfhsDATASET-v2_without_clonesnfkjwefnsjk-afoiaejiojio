//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: configurable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    double price;
    int quantity;
} Item;

void addItem(Item* items, int numItems, char* name, double price, int quantity) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }
    strcpy(items[numItems].name, name);
    items[numItems].price = price;
    items[numItems].quantity = quantity;
    numItems++;
}

void removeItem(Item* items, int numItems, char* name) {
    int i;
    for (i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            memmove(&items[i], &items[i+1], (numItems - i - 1) * sizeof(Item));
            numItems--;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

void printItems(Item* items, int numItems) {
    int i;
    printf("Items:\n");
    for (i = 0; i < numItems; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Laptop", 1000.00, 1);
    addItem(items, numItems, "Phone", 500.00, 2);
    addItem(items, numItems, "TV", 1500.00, 1);

    printItems(items, numItems);

    removeItem(items, numItems, "Phone");

    printItems(items, numItems);

    return 0;
}