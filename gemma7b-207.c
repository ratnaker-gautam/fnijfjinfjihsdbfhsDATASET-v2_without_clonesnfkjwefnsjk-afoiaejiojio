//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void updateItem(Item item) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, item.name) == 0) {
            items[i] = item;
            return;
        }
    }
    addItem(item);
}

void displayItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item item1 = {"Panadol", 10, 20.0};
    addItem(item1);

    Item item2 = {"Tylenol", 5, 18.0};
    addItem(item2);

    Item item3 = {"Brufen", 7, 22.0};
    addItem(item3);

    displayItems();

    item2.quantity = 12;
    updateItem(item2);

    displayItems();

    return 0;
}