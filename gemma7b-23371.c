//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: configurable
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

void addItem(char* name, int quantity, double price) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}

    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void updateItemQuantity(char* name, int quantity) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            break;
        }
    }
}

void printItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    addItem("Apple", 10, 1.25);
    addItem("Banana", 5, 0.89);
    addItem("Orange", 7, 1.00);
    printItems();

    updateItemQuantity("Banana", 12);
    printItems();

    return 0;
}