//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name[], int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Inventory full.\n");
}

void updateQuantity(char name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void calculateTotalCost(double *totalCost) {
    double totalCostValue = 0.0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        totalCostValue += items[i].quantity * items[i].price;
    }

    *totalCost = totalCostValue;
}

int main() {
    addItem("Apple", 10, 2.0);
    addItem("Banana", 5, 1.5);
    addItem("Orange", 7, 1.75);

    updateQuantity("Apple", 15);

    double totalCost = 0.0;
    calculateTotalCost(&totalCost);

    printf("Total cost: $%.2lf\n", totalCost);

    return 0;
}