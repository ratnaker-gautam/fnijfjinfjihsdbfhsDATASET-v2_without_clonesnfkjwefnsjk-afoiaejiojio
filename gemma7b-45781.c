//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: modular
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
    for (i = 0; items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        if (strcmp(name, items[i].name) == 0) {
            items[i].quantity = quantity;
            break;
        }
    }
}

double getItemPrice(char *name) {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        if (strcmp(name, items[i].name) == 0) {
            return items[i].price;
        }
    }
    return -1;
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    addItem(item1);

    Item item2 = {"Banana", 5, 1.50};
    addItem(item2);

    updateItemQuantity("Apple", 15);

    double price = getItemPrice("Banana");
    printf("Price of Banana: $%.2lf", price);

    return 0;
}