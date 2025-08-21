//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: calm
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

double calculateTotal(int items_count) {
    double total = 0.0;
    int i = 0;
    for (i = 0; i < items_count; i++) {
        total += items[i].quantity * items[i].price;
    }
    return total;
}

int main() {
    int items_count = 0;
    Item item;

    // Add items to the menu
    addItem(item);
    strcpy(item.name, "Coffee");
    item.quantity = 10;
    item.price = 50.0;
    addItem(item);
    strcpy(item.name, "Tea");
    item.quantity = 8;
    item.price = 40.0;

    // Calculate the total cost of the items
    double total = calculateTotal(items_count);

    // Print the total cost
    printf("Total cost: %.2lf", total);

    return 0;
}