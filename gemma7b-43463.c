//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    printf("Error: Item limit exceeded.\n");
}

void showItems() {
    for (int i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int calculateTotal(int items_count) {
    float total = 0;
    for (int i = 0; i < items_count; i++) {
        total += items[i].quantity * items[i].price;
    }

    return total;
}

void generateBill(int items_count) {
    printf("--------------------------------------------\n");
    printf("Item List:\n");
    showItems();

    printf("\nTotal Cost: %.2f\n", calculateTotal(items_count));

    printf("--------------------------------------------\n");
    printf("Thank you for your visit!\n");
}

int main() {
    addItem("Coffee", 5, 2.50);
    addItem("Tea", 3, 1.80);
    addItem("Juice", 2, 1.20);

    generateBill(3);

    return 0;
}