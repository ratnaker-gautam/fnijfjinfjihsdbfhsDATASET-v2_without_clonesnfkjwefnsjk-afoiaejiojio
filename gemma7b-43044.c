//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: funny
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

    printf("Error: Item limit reached!\n");
}

void printItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

double calculateTotal(int quantity) {
    double total = 0.0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (strcmp(items[i].name, "Cappuccino") == 0) {
            total += items[i].price * quantity;
        }
    }

    return total;
}

int main() {
    addItem("Cappuccino", 5, 3.50);
    addItem("Latte", 2, 2.00);
    addItem("Mocha", 1, 4.00);
    addItem("Americano", 3, 2.50);

    printItems();

    double total = calculateTotal(3);

    printf("Total: $%.2lf\n", total);

    return 0;
}