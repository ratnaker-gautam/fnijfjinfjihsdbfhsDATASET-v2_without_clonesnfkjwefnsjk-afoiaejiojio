//Gemma-7B DATASET v1.0 Category: Warehouse Management System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void initializeItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].price = 0.0f;
    }
}

void addItem(char *name, int quantity, float price) {
    for (int i = 0; items[i].name[0] != '\0'; i++) {
        if (strcmp(name, items[i].name) == 0) {
            items[i].quantity += quantity;
            return;
        }
    }

    // Item not found, add a new item
    int i = MAX_ITEMS - 1;
    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void showItems() {
    for (int i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int main() {
    initializeItems();

    addItem("Romeo", 10, 10.0f);
    addItem("Juliet", 20, 20.0f);
    addItem(" Mercutio", 15, 15.0f);
    addItem("Benvolio", 25, 25.0f);

    showItems();

    return 0;
}