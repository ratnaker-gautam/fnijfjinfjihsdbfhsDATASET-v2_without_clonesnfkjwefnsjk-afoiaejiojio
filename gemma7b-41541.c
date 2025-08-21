//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: Dennis Ritchie
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(char *name, int quantity, double price) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void displayItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

double calculateTotal() {
    int i = 0;
    double total = 0.0;
    for (; items[i].name[0] != '\0'; i++) {
        total += items[i].quantity * items[i].price;
    }
    return total;
}

int main() {
    addItem("Coffee", 10, 2.50);
    addItem("Tea", 5, 2.25);
    addItem("Juice", 7, 2.00);
    addItem("Soda", 8, 1.75);

    displayItems();

    double total = calculateTotal();
    printf("Total: $%.2lf\n", total);

    return 0;
}