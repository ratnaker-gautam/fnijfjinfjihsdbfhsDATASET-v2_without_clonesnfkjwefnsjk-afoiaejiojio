//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: detailed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    double amount;
    char category[50];
} item;

void addItem(item items[], int numItems, char* name, double amount, char* category) {
    strcpy(items[numItems].name, name);
    items[numItems].amount = amount;
    strcpy(items[numItems].category, category);
    numItems++;
}

void displayItems(item items[], int numItems) {
    printf("\nItem\tAmount\tCategory\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s\t%.2f\t%s\n", items[i].name, items[i].amount, items[i].category);
    }
}

void calculateTotal(item items[], int numItems, char* category) {
    double total = 0;
    int count = 0;

    for (int i = 0; i < numItems; i++) {
        if (strcmp(items[i].category, category) == 0) {
            total += items[i].amount;
            count++;
        }
    }

    if (count > 0) {
        printf("\nTotal for %s: $%.2f\n", category, total);
    } else {
        printf("\nNo items found in %s category.\n", category);
    }
}

int main() {
    item items[MAX_ITEMS];
    int numItems = 0;

    addItem(items, numItems, "Rent", 1000, "Housing");
    addItem(items, numItems, "Electricity", 75, "Utilities");
    addItem(items, numItems, "Water", 50, "Utilities");
    addItem(items, numItems, "Internet", 75, "Utilities");
    addItem(items, numItems, "Groceries", 200, "Food");
    addItem(items, numItems, "Dining Out", 75, "Food");
    addItem(items, numItems, "Gas", 50, "Transportation");
    addItem(items, numItems, "Car Payment", 300, "Transportation");
    addItem(items, numItems, "Clothing", 100, "Shopping");
    addItem(items, numItems, "Entertainment", 50, "Entertainment");

    displayItems(items, numItems);

    calculateTotal(items, numItems, "Housing");
    calculateTotal(items, numItems, "Food");
    calculateTotal(items, numItems, "Transportation");
    calculateTotal(items, numItems, "Entertainment");

    return 0;
}