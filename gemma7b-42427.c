//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: curious
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEM_NUM 10

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEM_NUM];

void addItem(char name[], int quantity, double price) {
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
    return;
}

double calculateTotal(int num) {
    double total = 0.0;
    for (int i = 0; i < num; i++) {
        total += items[i].quantity * items[i].price;
    }

    return total;
}

void printReceipt(int num) {
    printf("--------------------------------------------\n");
    printf("C Cafe Receipt\n");
    printf("--------------------------------------------\n");
    for (int i = 0; i < num; i++) {
        printf("%s: %d @ %.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }

    printf("Total: %.2lf\n", calculateTotal(num));
    printf("--------------------------------------------\n");
}

int main() {
    addItem("Cappuccino", 2, 3.50);
    addItem("Latte", 1, 2.50);
    addItem("Americano", 0, 2.00);
    addItem("Tea", 3, 1.50);

    printReceipt(4);

    return 0;
}