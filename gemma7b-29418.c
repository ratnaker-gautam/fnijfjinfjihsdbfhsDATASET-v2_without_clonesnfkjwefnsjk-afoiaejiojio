//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEM_NUM 10

typedef struct Item {
    char name[20];
    int price;
    int quantity;
} Item;

Item items[MAX_ITEM_NUM];

void addItem(char name[], int price, int quantity) {
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].price = price;
            items[i].quantity = quantity;
            return;
        }
    }

    printf("Error: item limit reached.\n");
}

void showItems() {
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %d - %d\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

int calculateTotal() {
    int total = 0;
    for (int i = 0; i < MAX_ITEM_NUM; i++) {
        if (items[i].name[0] != '\0') {
            total += items[i].price * items[i].quantity;
        }
    }

    return total;
}

void generateBill() {
    printf("------------------------\n");
    printf("C Cafe Bill\n");
    printf("------------------------\n");
    showItems();
    printf("Total: %d\n", calculateTotal());
    printf("------------------------\n");
    printf("Thank you for your visit!\n");
    printf("------------------------\n");
}

int main() {
    addItem("Coffee", 50, 10);
    addItem("Tea", 40, 5);
    addItem("Juice", 30, 2);

    generateBill();

    return 0;
}