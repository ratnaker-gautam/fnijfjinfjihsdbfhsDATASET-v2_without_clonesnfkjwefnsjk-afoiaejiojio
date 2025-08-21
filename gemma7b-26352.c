//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: decentralized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NUM 10

typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEM_NUM];

void addItem(char *name, float price, int quantity) {
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item list is full.\n");
}

void showItems() {
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

float calculateTotal() {
    float total = 0.0f;
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] != '\0') {
            total += items[i].price * items[i].quantity;
        }
    }

    return total;
}

void checkout() {
    float total = calculateTotal();
    printf("Total: %.2f\n", total);

    // Payment processing
    // (e.g., collect payment, record payment)

    printf("Thank you for your purchase.\n");
}

int main() {
    addItem("Coffee", 2.50, 5);
    addItem("Tea", 3.00, 3);
    addItem("Juice", 2.00, 2);

    showItems();

    checkout();

    return 0;
}