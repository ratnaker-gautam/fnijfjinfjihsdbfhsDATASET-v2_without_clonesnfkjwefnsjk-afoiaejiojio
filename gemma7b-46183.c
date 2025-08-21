//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: satisfied
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

double calculateTotal(int numItems) {
    double total = 0.0;
    int i = 0;
    for (; i < numItems; i++) {
        total += items[i].quantity * items[i].price;
    }
    return total;
}

void printBill(int numItems) {
    int i = 0;
    printf("---------------------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("---------------------------------------------------\n");
    for (; i < numItems; i++) {
        printf("%s - %d @ %.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
    printf("\nTotal: %.2lf\n", calculateTotal(numItems));
    printf("---------------------------------------------------\n");
}

int main() {
    Item item1 = {"Coffee", 5, 2.0};
    Item item2 = {"Tea", 3, 1.5};
    Item item3 = {"Juice", 2, 1.2};

    addItem(item1);
    addItem(item2);
    addItem(item3);

    printBill(3);

    return 0;
}