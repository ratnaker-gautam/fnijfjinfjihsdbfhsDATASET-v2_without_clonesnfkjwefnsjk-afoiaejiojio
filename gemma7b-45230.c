//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char *name, int quantity, double price) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {}
    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void showItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            break;
        }
    }
}

void updateItemPrice(char *name, double price) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].price = price;
            break;
        }
    }
}

int main() {
    addItem("Jet Fuel", 10, 10.0);
    addItem("Plasma Cutter", 5, 20.0);
    addItem("Nanobot Grenades", 2, 15.0);
    showItems();

    updateItemQuantity("Jet Fuel", 15);
    updateItemPrice("Plasma Cutter", 25.0);
    showItems();

    return 0;
}