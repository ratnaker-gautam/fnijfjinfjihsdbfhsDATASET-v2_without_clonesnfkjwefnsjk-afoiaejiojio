//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) { }
    items[i] = item;
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            break;
        }
    }
}

double calculateTotalCost(void) {
    double totalCost = 0.0;
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        totalCost += items[i].quantity * items[i].price;
    }
    return totalCost;
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    addItem(item1);

    Item item2 = {"Banana", 5, 0.80};
    addItem(item2);

    Item item3 = {"Orange", 7, 0.90};
    addItem(item3);

    updateItemQuantity("Apple", 15);

    double totalCost = calculateTotalCost();
    printf("Total cost: %.2lf", totalCost);

    return 0;
}