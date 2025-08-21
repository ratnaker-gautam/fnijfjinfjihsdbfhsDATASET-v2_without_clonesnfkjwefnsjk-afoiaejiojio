//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: cheerful
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        ;
    }
    items[i] = item;
}

void displayItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2f\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void updateItemQuantity(char name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Item not found.\n");
}

void calculateTotalCost(int totalQuantity) {
    int i = 0;
    float totalCost = 0.0f;
    for (; items[i].name[0] != '\0'; i++) {
        totalCost += items[i].price * items[i].quantity;
    }
    printf("Total cost: %.2f\n", totalCost);
}

int main() {
    Item item1 = {"Item 1", 10, 10.0f};
    addItem(item1);

    Item item2 = {"Item 2", 5, 15.0f};
    addItem(item2);

    displayItems();

    updateItemQuantity("Item 1", 15);

    displayItems();

    calculateTotalCost(20);

    return 0;
}