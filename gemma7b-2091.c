//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(char name[], float price, int quantity) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    strcpy(items[i].name, name);
    items[i].price = price;
    items[i].quantity = quantity;
}

void showItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s - %.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

void calculateTotal(int item_no) {
    float total = 0.0f;
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, items[item_no].name) == 0) {
            total += items[i].price * items[i].quantity;
        }
    }
    printf("Total: %.2f\n", total);
}

int main() {
    addItem("Coffee", 5.0f, 10);
    addItem("Tea", 3.0f, 5);
    addItem("Juice", 4.0f, 20);

    showItems();

    calculateTotal(1);

    return 0;
}