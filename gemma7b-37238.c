//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    float price;
    int quantity;
} Item;

Item items[MAX_ITEMS];

void addItem(char *name, float price, int quantity) {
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

void printItems() {
    for (int i = 0; items[i].name[0] != '\0'; i++) {
        printf("%s: %.2f, %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

int calculateTotal() {
    int total = 0;
    for (int i = 0; items[i].name[0] != '\0'; i++) {
        total += items[i].quantity * items[i].price;
    }

    return total;
}

void generateBill() {
    printf("----------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("----------------------------------------\n");
    printItems();
    printf("Total: $%d\n", calculateTotal());
    printf("----------------------------------------\n");
    printf("Thank you for your visit!\n");
}

int main() {
    addItem("Coffee", 2.50, 5);
    addItem("Tea", 1.25, 3);
    addItem("Juice", 1.50, 2);

    generateBill();

    return 0;
}