//Gemma-7B DATASET v1.0 Category: Product Inventory System ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[20];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }

    printf("Error: Inventory full.\n");
}

void updateItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == item.name[0]) {
            items[i] = item;
            return;
        }
    }

    printf("Error: Item not found.\n");
}

void listItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d @ $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int main() {
    Item item1 = {"Banana", 10, 1.25};
    addItem(item1);

    Item item2 = {"Apple", 5, 1.50};
    addItem(item2);

    Item item3 = {"Orange", 7, 1.75};
    addItem(item3);

    listItems();

    item2.quantity = 12;
    updateItem(item2);

    listItems();

    return 0;
}