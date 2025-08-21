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
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, item.name);
            items[i].quantity = item.quantity;
            items[i].price = item.price;
            return;
        }
    }

    printf("Error: Inventory is full.\n");
}

void updateItemQuantity(char *name, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void printItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    Item item1 = {"Apple", 10, 1.25};
    addItem(item1);

    Item item2 = {"Banana", 5, 0.80};
    addItem(item2);

    updateItemQuantity("Apple", 15);

    printItems();

    return 0;
}