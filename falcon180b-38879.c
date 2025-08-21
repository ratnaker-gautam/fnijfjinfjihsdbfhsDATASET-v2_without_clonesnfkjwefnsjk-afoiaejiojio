//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float cost;
    int quantity;
} Item;

void addItem(Item items[], int count, char name[], float cost, int quantity) {
    if(count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[count].name, name);
    items[count].cost = cost;
    items[count].quantity = quantity;
    count++;
}

void displayItems(Item items[], int count) {
    printf("Items:\n");
    for(int i = 0; i < count; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].cost, items[i].quantity);
    }
}

float calculateTotalCost(Item items[], int count) {
    float totalCost = 0.0;
    for(int i = 0; i < count; i++) {
        totalCost += items[i].cost * items[i].quantity;
    }
    return totalCost;
}

int main() {
    Item items[MAX_ITEMS];
    int count = 0;

    addItem(items, count, "Laptop", 1000.00, 1);
    addItem(items, count, "Phone", 500.00, 2);
    addItem(items, count, "TV", 800.00, 1);
    addItem(items, count, "Clothes", 200.00, 5);

    displayItems(items, count);

    printf("Total cost: $%.2f\n", calculateTotalCost(items, count));

    return 0;
}