//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: cheerful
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

void addItem(Item item) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

double calculateTotalCost(void) {
    int i = 0;
    double totalCost = 0.0;
    for (i = 0; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        totalCost += items[i].quantity * items[i].price;
    }
    return totalCost;
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    addItem(item1);

    Item item2 = {"Banana", 5, 0.80};
    addItem(item2);

    updateItemQuantity("Apple", 15);

    double totalCost = calculateTotalCost();
    printf("Total cost: $%.2lf\n", totalCost);

    return 0;
}