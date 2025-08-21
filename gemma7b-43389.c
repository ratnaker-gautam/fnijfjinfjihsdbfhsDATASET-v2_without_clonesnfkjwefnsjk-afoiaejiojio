//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name, int quantity, float price) {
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

void showItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void calculateTotal() {
    int totalQuantity = 0;
    float totalCost = 0.0f;

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            totalQuantity += items[i].quantity;
            totalCost += items[i].quantity * items[i].price;
        }
    }

    printf("Total items: %d\n", totalQuantity);
    printf("Total cost: $%.2f\n", totalCost);
}

int main() {
    addItem("Coffee", 5, 2.50);
    addItem("Tea", 3, 1.25);
    addItem("Juice", 2, 1.50);

    showItems();

    calculateTotal();

    return 0;
}