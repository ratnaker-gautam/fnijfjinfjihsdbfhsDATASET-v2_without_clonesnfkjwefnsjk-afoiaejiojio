//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(char name[], int quantity, float price) {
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
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int calculateTotal(int quantity, float price) {
    return quantity * price;
}

void generateBill() {
    int totalItems = 0;
    float totalAmount = 0.0f;
    printf("-------------------------------------------------------------------\n");
    printf("   C Cafe Billing System\n");
    printf("-------------------------------------------------------------------\n");

    showItems();

    printf("Enter the quantity of each item:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        int quantity = atoi(gets(items[i].name));
        items[i].quantity = quantity;
        totalItems += quantity;
        totalAmount += calculateTotal(quantity, items[i].price) * quantity;
    }

    printf("Total Items: %d\n", totalItems);
    printf("Total Amount: %.2f\n", totalAmount);

    printf("-------------------------------------------------------------------\n");
    printf("Thank you for your visit to C Cafe!\n");
    printf("-------------------------------------------------------------------\n");
}

int main() {
    addItem("Coffee", 10, 50.0f);
    addItem("Tea", 5, 30.0f);
    addItem("Juice", 7, 20.0f);

    generateBill();

    return 0;
}