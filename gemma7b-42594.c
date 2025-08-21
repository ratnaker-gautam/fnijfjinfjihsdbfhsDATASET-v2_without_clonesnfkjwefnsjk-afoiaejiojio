//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: protected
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

int getItemQuantity(char name[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].quantity;
        }
    }

    return -1;
}

double getItemPrice(char name[]) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].price;
        }
    }

    return -1;
}

int main() {
    addItem("Apple", 10, 1.25);
    addItem("Banana", 5, 0.89);
    addItem("Orange", 7, 1.50);

    int quantity = getItemQuantity("Apple");
    double price = getItemPrice("Banana");

    printf("Quantity of Apple: %d\n", quantity);
    printf("Price of Banana: %.2lf\n", price);

    return 0;
}