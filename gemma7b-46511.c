//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name[], int quantity, double price) {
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
            printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int calculateTotal() {
    int totalQuantity = 0;
    double totalCost = 0.0;

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            totalQuantity += items[i].quantity;
            totalCost += items[i].quantity * items[i].price;
        }
    }

    return totalQuantity;
}

double calculateTotalCost() {
    int totalQuantity = calculateTotal();
    double totalCost = 0.0;

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            totalCost += items[i].quantity * items[i].price;
        }
    }

    return totalCost;
}

void printReceipt() {
    printf("----------------------------------------\n");
    printf("C Cafe Receipt\n");
    printf("----------------------------------------\n");
    showItems();
    printf("Total Quantity: %d\n", calculateTotal());
    printf("Total Cost: $%.2lf\n", calculateTotalCost());
    printf("----------------------------------------\n");
    printf("Thank you for your visit!\n");
    printf("----------------------------------------\n");
}

int main() {
    addItem("Coffee", 5, 2.5);
    addItem("Tea", 3, 1.5);
    addItem("Juice", 2, 1.2);

    printReceipt();

    return 0;
}