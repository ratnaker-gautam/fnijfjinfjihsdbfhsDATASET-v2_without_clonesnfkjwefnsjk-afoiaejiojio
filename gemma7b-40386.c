//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(char name[], float price, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item list is full.\n");
}

void displayItems() {
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %.2f, %d\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

void calculateTotal(int totalItems, float totalAmount) {
    printf("Total items: %d\n", totalItems);
    printf("Total amount: %.2f\n", totalAmount);
    printf("Total cost: %.2f\n", totalAmount * totalItems);
}

int main() {
    addItem("Coffee", 2.50, 5);
    addItem("Tea", 3.00, 3);
    addItem("Juice", 2.00, 2);

    displayItems();

    int totalItems = 0;
    float totalAmount = 0.0f;

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            totalItems++;
            totalAmount += items[i].price * items[i].quantity;
        }
    }

    calculateTotal(totalItems, totalAmount);

    return 0;
}