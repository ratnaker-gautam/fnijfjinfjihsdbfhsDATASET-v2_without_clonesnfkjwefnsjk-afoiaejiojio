//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char* name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Item limit reached.\n");
}

void displayItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void calculateTotal(float total) {
    printf("Total: $%.2f\n", total);
}

int main() {
    addItem("Coffee", 5, 2.50);
    addItem("Tea", 3, 1.25);
    addItem("Juice", 2, 1.75);

    displayItems();

    float total = 0.0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        total += items[i].quantity * items[i].price;
    }

    calculateTotal(total);

    return 0;
}