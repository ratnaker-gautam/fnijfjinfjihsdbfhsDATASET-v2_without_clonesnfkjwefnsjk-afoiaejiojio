//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name, int quantity, float price) {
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

int getItemQuantity(char name) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].quantity;
        }
    }

    return -1;
}

void updateItemQuantity(char name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

int main() {
    addItem("Apple", 10, 1.2);
    addItem("Banana", 5, 1.5);
    addItem("Orange", 7, 1.8);

    int quantity = getItemQuantity("Apple");
    printf("Quantity of Apple: %d\n", quantity);

    updateItemQuantity("Banana", 12);
    quantity = getItemQuantity("Banana");
    printf("Quantity of Banana after update: %d\n", quantity);

    return 0;
}