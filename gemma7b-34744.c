//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: portable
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
    for (i = 0; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Item not found.\n");
}

void printInventory() {
    int i = 0;
    printf("Inventory:\n");
    for (i = 0; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    addItem(item1);

    Item item2 = {"Banana", 5, 1.50};
    addItem(item2);

    updateItemQuantity("Apple", 15);

    printInventory();

    return 0;
}