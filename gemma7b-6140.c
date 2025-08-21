//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: expert-level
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

void addItem(Item item) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            items[i] = item;
            return;
        }
    }

    printf("Error: Item list is full.\n");
}

float calculateTotal(int itemsCount) {
    float total = 0.0f;
    for (int i = 0; i < itemsCount; i++) {
        total += items[i].price * items[i].quantity;
    }

    return total;
}

void generateBill(int itemsCount) {
    printf("----------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("----------------------------------------\n");

    printf("Items:\n");
    for (int i = 0; i < itemsCount; i++) {
        printf("%s - %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
    }

    printf("\nTotal: $%.2f\n", calculateTotal(itemsCount));

    printf("----------------------------------------\n");
    printf("Thank you for your visit!\n");
    printf("----------------------------------------\n");
}

int main() {
    Item item1 = {"Coffee", 2.50f, 3};
    addItem(item1);

    Item item2 = {"Tea", 1.50f, 2};
    addItem(item2);

    Item item3 = {"Juice", 1.20f, 1};
    addItem(item3);

    generateBill(3);

    return 0;
}