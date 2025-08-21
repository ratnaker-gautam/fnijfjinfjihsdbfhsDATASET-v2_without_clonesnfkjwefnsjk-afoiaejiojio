//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: interoperable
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
    for (i = 0; items[i].name[0] != '\0'; i++) {}
    memcpy(items[i].name, item.name, 20);
    items[i].quantity = item.quantity;
    items[i].price = item.price;
}

void displayItems() {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            break;
        }
    }
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    addItem(item1);

    Item item2 = {"Banana", 5, 0.80};
    addItem(item2);

    displayItems();

    updateItemQuantity("Apple", 15);

    displayItems();

    return 0;
}