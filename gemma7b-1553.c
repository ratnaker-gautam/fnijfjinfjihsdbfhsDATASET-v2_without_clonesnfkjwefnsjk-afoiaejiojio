//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name, int quantity, double price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Item limit exceeded.\n");
}

double calculateTotal() {
    double total = 0.0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            total += items[i].quantity * items[i].price;
        }
    }
    return total;
}

void generateBill() {
    printf("------------------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("------------------------------------------------\n");
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d @ %.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
    printf("\nTotal: %.2lf\n", calculateTotal());
    printf("\nThank you for your visit to C Cafe.\n");
    printf("------------------------------------------------\n");
}

int main() {
    addItem("Coffee", 5, 2.50);
    addItem("Tea", 3, 2.20);
    addItem("Juice", 2, 2.00);
    addItem("Sandwich", 1, 4.00);

    generateBill();

    return 0;
}