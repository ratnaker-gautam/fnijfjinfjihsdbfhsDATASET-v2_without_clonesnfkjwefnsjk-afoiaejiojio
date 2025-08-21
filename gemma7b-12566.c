//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[20];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void updateInventory(Item item) {
    int i = findItemIndex(item.name);
    if (i == -1) {
        addItem(item);
    } else {
        items[i].quantity += item.quantity;
    }
}

void addItem(Item item) {
    int i = findItemIndex(item.name);
    if (i == -1) {
        items[MAX_ITEMS - 1] = item;
        items[MAX_ITEMS - 1].quantity = 1;
    } else {
        items[i].quantity++;
    }
}

int findItemIndex(char *name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void printInventory() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    Item item2 = {"Banana", 5, 0.80};
    Item item3 = {"Orange", 7, 0.90};

    updateInventory(item1);
    updateInventory(item2);
    updateInventory(item3);

    printInventory();

    return 0;
}