//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: brave
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEM_NUM 10

typedef struct Item {
    char name[20];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEM_NUM];

void addItem(char name, int quantity, double price) {
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }
    printf("Error: item limit reached.\n");
}

void displayItems() {
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

double calculateTotal() {
    double total = 0;
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] != '\0') {
            total += items[i].quantity * items[i].price;
        }
    }
    return total;
}

int main() {
    addItem("Coffee", 5, 2.5);
    addItem("Tea", 3, 2.0);
    addItem("Juice", 2, 1.5);

    displayItems();

    double total = calculateTotal();
    printf("Total: $%.2lf\n", total);

    return 0;
}