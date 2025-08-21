//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: optimized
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

void removeItem(char name[]) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].name[0] = '\0';
            return;
        }
    }
    printf("Item not found.\n");
}

void displayItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    Item item1 = {"Item 1", 10, 10.0};
    addItem(item1);

    Item item2 = {"Item 2", 5, 15.0};
    addItem(item2);

    updateItem(item1);
    item1.quantity = 15;

    removeItem("Item 2");

    displayItems();

    return 0;
}