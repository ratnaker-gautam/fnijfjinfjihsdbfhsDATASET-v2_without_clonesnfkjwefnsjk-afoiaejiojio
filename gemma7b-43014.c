//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: automated
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }
    printf("Error: Item list full.\n");
}

void displayItems() {
    int i = 0;
    printf("Items:\n");
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void calculateTotal() {
    int i = 0;
    float total = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            total += items[i].quantity * items[i].price;
        }
    }
    printf("Total: %.2f\n", total);
}

int main() {
    Item item1 = {"Coffee", 5, 2.50};
    addItem(item1);

    Item item2 = {"Tea", 3, 1.20};
    addItem(item2);

    Item item3 = {"Juice", 2, 1.80};
    addItem(item3);

    displayItems();
    calculateTotal();

    return 0;
}