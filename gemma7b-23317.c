//Gemma-7B DATASET v1.0 Category: Cafe Billing System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ITEMS 10

typedef struct Item {
    char name[20];
    int quantity;
    float price;
} Item;

Item items[MAX_ITEMS];

void initializeItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        items[i].name[0] = '\0';
        items[i].quantity = 0;
        items[i].price = 0.0f;
    }
}

void addItem(char* name, int quantity, float price) {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] == '\0') {
            strcpy(items[i].name, name);
            items[i].quantity = quantity;
            items[i].price = price;
            return;
        }
    }

    // If no empty slot found, expand the array
    printf("Error: Item list is full.\n");
}

void displayItems() {
    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            printf("%s: %d, $%.2f\n", items[i].name, items[i].quantity, items[i].price);
        }
    }
}

int calculateTotal() {
    int totalQuantity = 0;
    float totalPrice = 0.0f;

    for (int i = 0; i < MAX_ITEMS; i++) {
        if (items[i].name[0] != '\0') {
            totalQuantity += items[i].quantity;
            totalPrice += items[i].quantity * items[i].price;
        }
    }

    return totalQuantity;
}

int main() {
    initializeItems();

    addItem("C-Cola", 5, 2.0f);
    addItem("Water", 10, 1.5f);
    addItem("Energy Drink", 2, 3.0f);

    displayItems();

    int totalQuantity = calculateTotal();
    float totalCost = totalQuantity * items[0].price;

    printf("Total items: %d\n", totalQuantity);
    printf("Total cost: $%.2f\n", totalCost);

    return 0;
}