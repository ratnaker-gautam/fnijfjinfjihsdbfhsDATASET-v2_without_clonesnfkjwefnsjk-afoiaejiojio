//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(char *name, float price, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name == NULL) {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void showItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name) {
            printf("%s - %.2f, %d\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

int calculateTotal(int items_count) {
    float total = 0.0f;
    for (int i = 0; i < items_count; i++) {
        total += items[i].price * items[i].quantity;
    }

    return total;
}

int main() {
    addItem("Coffee", 5.0f, 10);
    addItem("Tea", 3.0f, 5);
    addItem("Juice", 2.0f, 2);

    showItems();

    int total = calculateTotal(3);
    printf("Total: %.2f\n", total);

    return 0;
}