//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name[], int quantity, float price) {
    int i = 0;
    for (; i < MAX_ITEMS && items[i].name[0] != '\0'; i++) {}
    items[i].name[0] = '\0';
    strcpy(items[i].name, name);
    items[i].quantity = quantity;
    items[i].price = price;
}

void displayItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

int calculateTotal() {
    int i = 0;
    float total = 0.0f;
    for (; items[i].name[0] != '\0'; i++) {
        total += items[i].quantity * items[i].price;
    }
    return total;
}

void generateBill() {
    printf("---------------------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("---------------------------------------------------\n");
    displayItems();
    printf("Total: %.2f\n", calculateTotal());
    printf("---------------------------------------------------\n");
    printf("Thank you for your visit!\n");
    printf("---------------------------------------------------\n");
}

int main() {
    addItem("Coffee", 5, 2.5f);
    addItem("Tea", 3, 3.0f);
    addItem("Juice", 2, 1.5f);

    generateBill();

    return 0;
}