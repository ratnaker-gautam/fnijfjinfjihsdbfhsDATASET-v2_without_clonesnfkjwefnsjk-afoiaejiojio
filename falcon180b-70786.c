//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[30];
    float price;
    int quantity;
} item;

void addItem(item* items, int numItems, char* name, float price, int quantity) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity += quantity;
            return;
        }
    }
    items[numItems].name[0] = '\0';
    strcpy(items[numItems].name, name);
    items[numItems].price = price;
    items[numItems].quantity = quantity;
    numItems++;
}

void removeItem(item* items, int numItems, char* name) {
    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = 0;
            return;
        }
    }
}

void printItems(item* items, int numItems) {
    for (int i = 0; i < numItems; i++) {
        if (items[i].quantity > 0) {
            printf("%s: $%.2f (x %d)\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

int main() {
    item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Apple", 0.50, 10);
    addItem(items, numItems, "Banana", 0.25, 20);
    addItem(items, numItems, "Orange", 0.75, 5);

    printItems(items, numItems);

    removeItem(items, numItems, "Banana");

    printItems(items, numItems);

    return 0;
}