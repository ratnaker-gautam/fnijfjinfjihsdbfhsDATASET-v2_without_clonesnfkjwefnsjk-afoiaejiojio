//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: retro
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct item {
    char name[20];
    float price;
    int quantity;
} item_t;

item_t items[MAX_ITEMS];

void initializeItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].price = 0.0f;
        items[i].quantity = 0;
    }
}

void addItem(char* name, float price, int quantity) {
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

void displayItems() {
    printf("Items:\n");
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s - %.2f (Q: %d)\n", items[i].name, items[i].price, items[i].quantity);
        }
    }
}

int calculateTotal() {
    int total = 0;
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            total += items[i].quantity * items[i].price;
        }
    }

    return total;
}

void printReceipt() {
    printf("----------------------------------------\n");
    printf("C Cafe Receipt\n");
    printf("----------------------------------------\n");
    displayItems();
    printf("Total: %.2f\n", calculateTotal());
    printf("----------------------------------------\n");
    printf("Thank you for your visit!\n");
    printf("----------------------------------------\n");
}

int main() {
    initializeItems();

    addItem("Coffee", 2.50, 5);
    addItem("Tea", 3.00, 2);
    addItem("Juice", 2.00, 3);

    displayItems();

    printReceipt();

    return 0;
}