//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: post-apocalyptic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void displayInventory() {
    int i = 0;
    printf("Inventory:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity > 0) {
            printf("%s: %d units @ $%.2f each\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void addItem(char *name, int quantity, float price) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].quantity == 0) {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Inventory is full.\n");
}

void updateQuantity(char *name, int quantity) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

int main() {
    addItem("Water", 10, 2.50);
    addItem("Food", 5, 1.25);
    addItem("Weapons", 2, 4.00);
    displayInventory();

    updateQuantity("Food", 8);
    displayInventory();

    return 0;
}