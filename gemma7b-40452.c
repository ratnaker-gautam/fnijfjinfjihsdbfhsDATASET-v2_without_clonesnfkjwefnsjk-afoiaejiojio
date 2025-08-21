//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: secure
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
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}

    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void updateItemQuantity(char name, int quantity) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Item not found: %s", name);
}

double getItemPrice(char name) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].price;
        }
    }

    printf("Item not found: %s", name);
    return -1;
}

int main() {
    addItem("Apple", 10, 1.2);
    addItem("Banana", 5, 1.5);
    addItem("Orange", 7, 1.8);

    updateItemQuantity("Apple", 15);

    double price = getItemPrice("Banana");
    printf("Price of Banana: $%.2lf", price);

    return 0;
}