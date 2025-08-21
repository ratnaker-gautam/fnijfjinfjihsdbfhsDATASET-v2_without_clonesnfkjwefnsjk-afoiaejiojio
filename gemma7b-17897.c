//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: protected
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char *name, int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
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

double calculateTotalCost() {
    double totalCost = 0.0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        totalCost += items[i].quantity * items[i].price;
    }

    return totalCost;
}

int main() {
    addItem("Apple", 10, 1.20);
    addItem("Orange", 8, 1.50);
    addItem("Banana", 12, 1.80);

    updateQuantity("Apple", 15);

    double totalCost = calculateTotalCost();

    printf("Total cost: $%.2lf\n", totalCost);

    return 0;
}