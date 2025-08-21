//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50

typedef struct {
    char name[MAX_NAME_LEN];
    float price;
} Item;

void addItem(Item* items, int count, char* name, float price) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strncpy(items[count].name, name, MAX_NAME_LEN);
    items[count].price = price;
    count++;
}

void removeItem(Item* items, int count) {
    if (count <= 0) {
        printf("Error: Invalid item count.\n");
        return;
    }

    count--;
}

void updateItem(Item* items, int count, char* name, float price) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strncpy(items[count].name, name, MAX_NAME_LEN);
    items[count].price = price;
}

void printItems(Item* items, int count) {
    printf("Items:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f\n", items[i].name, items[i].price);
    }
}

int main() {
    Item items[MAX_ITEMS];
    int count = 0;

    addItem(items, count, "Groceries", 100.00);
    addItem(items, count, "Rent", 800.00);
    addItem(items, count, "Utilities", 150.00);

    printItems(items, count);

    removeItem(items, count);

    printItems(items, count);

    updateItem(items, count, "Groceries", 75.00);

    printItems(items, count);

    return 0;
}