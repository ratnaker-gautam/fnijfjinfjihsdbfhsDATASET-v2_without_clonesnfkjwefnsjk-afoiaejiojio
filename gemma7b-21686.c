//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEM_NUM 10

typedef struct Item {
    char name[20];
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
}

void displayItems() {
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d - %.2lf\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

double calculateTotal() {
    double total = 0.0;
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] != '\0') {
            total += items[i].quantity * items[i].price;
        }
    }

    return total;
}

void generateBill() {
    printf("----------------------------------------\n");
    printf("C Cafe Billing System\n");
    printf("----------------------------------------\n");
    displayItems();
    printf("Total: %.2lf\n", calculateTotal());
    printf("----------------------------------------\n");
    printf("Thank you for your visit!\n");
    printf("----------------------------------------\n");
}

int main() {
    addItem("Coffee", 5, 2.5);
    addItem("Tea", 3, 1.5);
    addItem("Juice", 2, 1.2);

    generateBill();

    return 0;
}