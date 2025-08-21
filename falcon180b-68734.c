//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: automated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 100

// structure for expense items
typedef struct {
    char name[50];
    float price;
    int quantity;
} expenseItem;

// function to add an expense item
void addItem(expenseItem* items, int count, char* name, float price, int quantity) {
    if (count >= MAX_ITEMS) {
        printf("Error: Maximum number of items reached.\n");
        return;
    }

    strcpy(items[count].name, name);
    items[count].price = price;
    items[count].quantity = quantity;

    printf("Item added: %s\n", name);
}

// function to display all expense items
void displayItems(expenseItem* items, int count) {
    if (count == 0) {
        printf("No items found.\n");
        return;
    }

    printf("Expense items:\n");
    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f - %d\n", items[i].name, items[i].price, items[i].quantity);
    }
}

// function to calculate total expense
float calculateTotal(expenseItem* items, int count) {
    float total = 0.0;

    for (int i = 0; i < count; i++) {
        total += items[i].price * items[i].quantity;
    }

    return total;
}

// main function
int main() {
    expenseItem items[MAX_ITEMS];
    int count = 0;

    // add some sample items
    addItem(items, count, "Laptop", 1000.00, 1);
    addItem(items, count, "Monitor", 200.00, 2);
    addItem(items, count, "Keyboard", 50.00, 1);

    // display all items
    displayItems(items, count);

    // calculate total expense
    float total = calculateTotal(items, count);
    printf("Total expense: $%.2f\n", total);

    return 0;
}