//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: accurate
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
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void displayItems() {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

void calculateTotal() {
    int i = 0;
    float total = 0.0f;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            total += items[i].price * items[i].quantity;
        }
    }

    printf("Total: %.2f\n", total);
}

int main() {
    addItem("Coffee", 2.50, 5);
    addItem("Tea", 3.00, 3);
    addItem("Juice", 4.00, 2);
    displayItems();
    calculateTotal();

    return 0;
}