//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: satisfied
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
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void updateQuantity(Item item, int quantity) {
    item.quantity = quantity;
}

double calculateTotalCost(Item item) {
    return item.quantity * item.price;
}

void printItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    addItem(item1);

    Item item2 = {"Banana", 5, 1.50};
    addItem(item2);

    updateQuantity(item1, 15);

    printItems();

    double totalCost = calculateTotalCost(item1);
    printf("Total cost of item1: $%.2lf\n", totalCost);

    return 0;
}