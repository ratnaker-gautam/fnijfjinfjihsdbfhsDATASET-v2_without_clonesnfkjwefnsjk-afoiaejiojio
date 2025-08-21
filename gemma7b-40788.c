//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NUM 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEM_NUM];

void addItem(Item item) {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        if (strcmp(item.name, items[i].name) == 0) {
            items[i].quantity++;
            return;
        }
    }
    items[i] = item;
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        if (strcmp(name, items[i].name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Error: Item not found.\n");
}

void printItems() {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item item1 = {"Apple", 10, 1.20};
    addItem(item1);

    Item item2 = {"Banana", 5, 1.50};
    addItem(item2);

    updateItemQuantity("Apple", 15);

    printItems();

    return 0;
}