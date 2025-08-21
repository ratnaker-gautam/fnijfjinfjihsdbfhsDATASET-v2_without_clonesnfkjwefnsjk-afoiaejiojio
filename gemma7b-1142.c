//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: romantic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(char name, float price, int quantity) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void showItems() {
    for (int i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s - %.2f, %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

float calculateTotal() {
    float total = 0.0f;
    for (int i = 0; items[i].name[0] != '\0'; i++) {
        total += items[i].price * items[i].quantity;
    }

    return total;
}

void generateBill() {
    printf("------------------------------------------------------------\n");
    printf("Roses Cafe - A Place Where Hearts Bloom\n");
    printf("------------------------------------------------------------\n");
    printf("Items:\n");
    showItems();
    printf("\nTotal: %.2f\n", calculateTotal());
    printf("\nThank you for visiting Roses Cafe. We hope to see you again soon!\n");
    printf("------------------------------------------------------------\n");
}

int main() {
    addItem("Cappuccino", 3.50, 2);
    addItem("Latte", 2.50, 3);
    addItem("Mocha", 4.00, 1);
    addItem("Frappuccino", 5.00, 0);

    generateBill();

    return 0;
}