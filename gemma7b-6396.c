//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i] = item;
}

void printItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int calculateTotal(int quantity, float price) {
    return quantity * price;
}

void generateBill() {
    int i = 0;
    float total = 0.0f;
    for (; items[i].name[0] != '\0'; i++) {
        total += calculateTotal(items[i].quantity, items[i].price);
    }
    printf("Total: %.2f\n", total);
}

int main() {
    Item item1 = {"Coffee", 2, 5.0f};
    addItem(item1);

    Item item2 = {"Tea", 3, 3.5f};
    addItem(item2);

    Item item3 = {"Juice", 1, 4.0f};
    addItem(item3);

    printItems();

    generateBill();

    return 0;
}