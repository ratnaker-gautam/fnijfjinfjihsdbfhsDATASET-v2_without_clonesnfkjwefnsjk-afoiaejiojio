//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: happy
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

void addItem(Item item) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Item not found.\n");
}

double calculateTotalCost(void) {
    double totalCost = 0.0;
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        totalCost += items[i].quantity * items[i].price;
    }
    return totalCost;
}

void printItems(void) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, %.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item item1 = {"Item 1", 10, 10.0};
    addItem(item1);

    Item item2 = {"Item 2", 5, 15.0};
    addItem(item2);

    updateItemQuantity("Item 1", 15);

    printItems();

    double totalCost = calculateTotalCost();
    printf("Total cost: %.2lf\n", totalCost);

    return 0;
}