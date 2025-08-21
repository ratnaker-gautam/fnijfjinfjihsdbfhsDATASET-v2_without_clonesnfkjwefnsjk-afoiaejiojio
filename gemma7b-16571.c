//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: complete
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char* name, int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i].name[0] = name[0];
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Inventory full.\n");
}

void updateItemQuantity(char* name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

double getItemPrice(char* name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].price;
        }
    }

    printf("Error: Item not found.\n");
    return -1;
}

int main() {
    addItem("Apple", 10, 1.2);
    addItem("Orange", 15, 1.5);
    addItem("Banana", 20, 1.8);

    updateItemQuantity("Apple", 12);

    double price = getItemPrice("Orange");
    printf("Price of Orange: $%.2lf\n", price);

    return 0;
}