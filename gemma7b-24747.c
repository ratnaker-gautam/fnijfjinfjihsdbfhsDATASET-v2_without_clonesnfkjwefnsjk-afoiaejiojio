//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: Dennis Ritchie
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

void addItem(Item item) {
    int i = 0;
    for (i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }
    printf("Error: Item limit exceeded.\n");
}

void printItems() {
    int i = 0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s: %d @ $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

double calculateTotal() {
    int i = 0;
    double total = 0.0;
    for (i = 0; items[i].name[0] != '\0'; i++) {
        total += items[i].quantity * items[i].price;
    }
    return total;
}

void generateBill() {
    printf("------------------------------------------------\n");
    printf("C Cafe Bill\n");
    printf("------------------------------------------------\n");
    printItems();
    printf("Total: $%.2lf\n", calculateTotal());
    printf("------------------------------------------------\n");
    printf("Thank you for your visit!\n");
    printf("------------------------------------------------\n");
}

int main() {
    Item item1 = {"Coffee", 5, 2.50};
    addItem(item1);

    Item item2 = {"Tea", 3, 1.25};
    addItem(item2);

    Item item3 = {"Juice", 2, 1.50};
    addItem(item3);

    generateBill();

    return 0;
}