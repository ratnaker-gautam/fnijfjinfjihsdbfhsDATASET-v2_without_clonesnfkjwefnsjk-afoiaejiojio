//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: happy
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
        printf("Sorry, you can only add up to %d items!\n", MAX_ITEMS);
        return;
    }

    strcpy(items[numItems].name, name);
    items[numItems].price = price;
    items[numItems].quantity = quantity;
    numItems++;
}

void printItems(Item* items, int numItems) {
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void calculateTotal(Item* items, int numItems) {
    float total = 0;

    printf("\nTotal:\n");
    for (int i = 0; i < numItems; i++) {
        total += items[i].price * items[i].quantity;
        printf("%s - $%.2f - %d = $%.2f\n", items[i].name, items[i].price, items[i].quantity, items[i].price * items[i].quantity);
    }

    printf("\nTotal cost: $%.2f\n", total);
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Apples", 1.50, 5);
    addItem(items, numItems, "Oranges", 2.00, 3);
    addItem(items, numItems, "Bananas", 1.25, 10);

    printItems(items, numItems);
    calculateTotal(items, numItems);

    return 0;
}