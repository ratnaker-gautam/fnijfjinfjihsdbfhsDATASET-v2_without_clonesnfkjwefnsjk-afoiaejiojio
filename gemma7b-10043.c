//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: modular
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void displayItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void calculateTotal(int total) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        total += items[i].quantity * items[i].price;
    }
}

void generateBill() {
    int total = 0;
    calculateTotal(total);
    printf("Total: $%.2f\n", total);
    printf("-------------------\n");
}

int main() {
    Item item1 = {"Coffee", 10, 2.50};
    Item item2 = {"Tea", 5, 1.20};
    Item item3 = {"Juice", 7, 1.80};

    addItem(item1);
    addItem(item2);
    addItem(item3);

    displayItems();

    generateBill();

    return 0;
}