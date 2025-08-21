//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: sophisticated
#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_ITEM_NUM 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEM_NUM];

void addItem(char name[], int quantity, float price) {
    int i = 0;
    for (; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: Item limit reached.\n");
}

void displayItems() {
    int i = 0;
    printf("Items:\n");
    for (; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

void calculateTotal(int numItems) {
    int i = 0;
    float total = 0.0f;
    for (; i < numItems; i++) {
        total += items[i].quantity * items[i].price;
    }
    printf("Total: %.2f\n", total);
}

int main() {
    addItem("Coffee", 10, 2.50);
    addItem("Tea", 5, 3.00);
    addItem("Juice", 7, 2.20);

    displayItems();

    calculateTotal(3);

    return 0;
}