//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }

    printf("Error: Inventory is full.\n");
}

void updateQuantity(char *name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void calculateTotalCost(float *totalCost) {
    *totalCost = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        *totalCost += items[i].quantity * items[i].price;
    }
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    addItem(item1);

    Item item2 = {"Banana", 5, 1.50};
    addItem(item2);

    updateQuantity("Apple", 15);

    float totalCost;
    calculateTotalCost(&totalCost);

    printf("Total cost: $%.2f\n", totalCost);

    return 0;
}