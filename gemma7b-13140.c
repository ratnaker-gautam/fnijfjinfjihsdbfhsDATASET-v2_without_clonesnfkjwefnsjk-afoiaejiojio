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
    memcpy(items[i].name, item.name, 50);
    items[i].quantity = item.quantity;
    items[i].price = item.price;
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Item not found.\n");
}

void printItem(char *name) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            printf("Name: %s\n", items[i].name);
            printf("Quantity: %d\n", items[i].quantity);
            printf("Price: %.2f\n", items[i].price);
            return;
        }
    }
    printf("Item not found.\n");
}

int main() {
    Item item1 = {"Item A", 10, 10.0};
    addItem(item1);

    Item item2 = {"Item B", 20, 20.0};
    addItem(item2);

    updateItemQuantity("Item A", 15);

    printItem("Item A");

    return 0;
}