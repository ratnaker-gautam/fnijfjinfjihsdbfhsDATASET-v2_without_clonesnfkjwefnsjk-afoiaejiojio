//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: introspective
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void updateInventory(Item item) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name == item.name) {
            items[i].quantity++;
            break;
        }
    }
    if (i == MAX_ITEMS) {
        items[MAX_ITEMS - 1] = item;
    }
}

void calculateTotal(Item item) {
    int i = 0;
    float total = 0.0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name == item.name) {
            total += items[i].quantity * items[i].price;
        }
    }
    printf("Total cost of %s: $%.2f\n", item.name, total);
}

int main() {
    Item item1 = {"Coffee", 5, 2.50};
    Item item2 = {"Tea", 3, 1.75};
    Item item3 = {"Juice", 2, 1.99};

    updateInventory(item1);
    updateInventory(item2);
    updateInventory(item3);

    calculateTotal(item1);
    calculateTotal(item2);
    calculateTotal(item3);

    return 0;
}