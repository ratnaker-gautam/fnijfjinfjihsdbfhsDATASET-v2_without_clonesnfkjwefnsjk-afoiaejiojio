//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS] = {
    {"Cappuccino", 0, 3.50},
    {"Latte", 0, 2.50},
    {"Americano", 0, 2.00},
    {"Mocha", 0, 3.00},
    {"Macchiato", 0, 2.00},
    {"Espresso", 0, 2.50},
    {"Tea", 0, 1.50},
    {"Coffee", 0, 1.00},
    {"Smoothie", 0, 2.00},
    {"Juice", 0, 1.50}
};

void updateItemQuantity(char* itemName, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, itemName) == 0) {
            items[i].quantity = quantity;
        }
    }
}

int calculateTotalCost() {
    int totalCost = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        totalCost += items[i].quantity * items[i].price;
    }
    return totalCost;
}

void printReceipt() {
    printf("Romeo & Juliet Coffee Shop\n");
    printf("------------------------\n");
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        printf("%s: %d @ $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
    printf("Total Cost: $%d\n", calculateTotalCost());
    printf("Thank you for your order, Juliet! Have a nice day, Romeo!\n");
}

int main() {
    updateItemQuantity("Cappuccino", 2);
    updateItemQuantity("Latte", 1);
    updateItemQuantity("Mocha", 1);
    printReceipt();

    return 0;
}