//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

int getItemQuantity(char *name) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].quantity;
        }
    }
    return -1;
}

double getItemPrice(char *name) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            return items[i].price;
        }
    }
    return -1;
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
        }
    }
}

void updateItemPrice(char *name, double price) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].price = price;
        }
    }
}

int main() {
    Item item1 = {"Item 1", 10, 10.0};
    addItem(item1);

    Item item2 = {"Item 2", 5, 20.0};
    addItem(item2);

    Item item3 = {"Item 3", 7, 30.0};
    addItem(item3);

    int quantity = getItemQuantity("Item 2");
    printf("Quantity of Item 2: %d\n", quantity);

    double price = getItemPrice("Item 3");
    printf("Price of Item 3: %.2lf\n", price);

    updateItemQuantity("Item 1", 15);
    updateItemPrice("Item 2", 25.0);

    quantity = getItemQuantity("Item 1");
    printf("Updated quantity of Item 1: %d\n", quantity);

    price = getItemPrice("Item 2");
    printf("Updated price of Item 2: %.2lf\n", price);

    return 0;
}