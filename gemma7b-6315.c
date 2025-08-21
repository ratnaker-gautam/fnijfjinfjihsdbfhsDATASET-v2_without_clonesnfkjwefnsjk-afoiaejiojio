//Gemma-7B DATASET v1.0 Category: Medical Store Management System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct Item {
    char name[50];
    int quantity;
    double price;
} Item;

Item items[MAX_ITEMS];

void addItem(Item item) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
    }
    items[i] = item;
}

void displayItems() {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        printf("%s - %d - %.2lf\n", items[i].name, items[i].quantity, items[i].price);
    }
}

void updateItemQuantity(char *name, int quantity) {
    int i = 0;
    for (; items[i].name[0] != '\0'; i++) {
        if (strcmp(items[i].name, name) == 0) {
            items[i].quantity = quantity;
            return;
        }
    }
    printf("Item not found.\n");
}

void calculateTotalCost(double *total_cost) {
    int i = 0;
    double total_cost_temp = 0.0;
    for (; items[i].name[0] != '\0'; i++) {
        total_cost_temp += items[i].quantity * items[i].price;
    }
    *total_cost = total_cost_temp;
}

int main() {
    Item item1 = {"Item 1", 10, 10.0};
    addItem(item1);

    Item item2 = {"Item 2", 5, 20.0};
    addItem(item2);

    displayItems();

    updateItemQuantity("Item 1", 15);

    displayItems();

    double total_cost = 0.0;
    calculateTotalCost(&total_cost);

    printf("Total cost: %.2lf\n", total_cost);

    return 0;
}