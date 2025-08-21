//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_PRICE_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    char price[MAX_PRICE_LEN];
} Item;

void addItem(Item *items, int numItems, char *name, char *price) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[numItems].name, name);
    strcpy(items[numItems].price, price);

    numItems++;
}

void displayItems(Item *items, int numItems) {
    printf("Items:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s - $%s\n", items[i].name, items[i].price);
    }
}

void calculateTotal(Item *items, int numItems) {
    float total = 0.0;

    for (int i = 0; i < numItems; i++) {
        total += atof(items[i].price);
    }

    printf("Total Expense: $%.2f\n", total);
}

int main() {
    Item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Laptop", "1000");
    addItem(items, numItems, "Phone", "500");
    addItem(items, numItems, "Tablet", "300");

    displayItems(items, numItems);
    calculateTotal(items, numItems);

    return 0;
}