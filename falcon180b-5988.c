//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

typedef struct {
    char name[50];
    float amount;
    char category[50];
} item;

void addItem(item items[], int count, char name[], float amount, char category[]) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum items reached.\n");
        return;
    }

    strcpy(items[count].name, name);
    items[count].amount = amount;
    strcpy(items[count].category, category);

    count++;
}

void displayItems(item items[], int count) {
    printf("Items:\n");

    for (int i = 0; i < count; i++) {
        printf("%s - %.2f - %s\n", items[i].name, items[i].amount, items[i].category);
    }
}

void calculateTotal(item items[], int count, char category[]) {
    float total = 0;

    for (int i = 0; i < count; i++) {
        if (strcmp(items[i].category, category) == 0) {
            total += items[i].amount;
        }
    }

    printf("Total for %s: $%.2f\n", category, total);
}

int main() {
    item items[MAX_ITEMS];
    int count = 0;

    addItem(items, count, "Rent", 1000, "Housing");
    addItem(items, count, "Electricity", 50, "Utilities");
    addItem(items, count, "Water", 30, "Utilities");
    addItem(items, count, "Internet", 80, "Utilities");
    addItem(items, count, "Groceries", 200, "Food");
    addItem(items, count, "Dining Out", 100, "Food");
    addItem(items, count, "Gas", 50, "Transportation");
    addItem(items, count, "Car Payment", 300, "Transportation");
    addItem(items, count, "Insurance", 100, "Insurance");
    addItem(items, count, "Health Insurance", 150, "Insurance");
    addItem(items, count, "Entertainment", 50, "Entertainment");

    displayItems(items, count);

    calculateTotal(items, count, "Food");
    calculateTotal(items, count, "Utilities");
    calculateTotal(items, count, "Transportation");
    calculateTotal(items, count, "Insurance");
    calculateTotal(items, count, "Entertainment");

    return 0;
}