//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 1000
#define MAX_NAME_LENGTH 100

// Struct to represent an expense item
typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
    int date;
} ExpenseItem;

// Function to add an expense item
void addExpense(ExpenseItem *expenses, int numItems, char *name, float amount, int date) {
    if (numItems >= MAX_ITEMS) {
        printf("Error: Expense limit reached.\n");
        return;
    }

    strncpy(expenses[numItems].name, name, MAX_NAME_LENGTH);
    expenses[numItems].amount = amount;
    expenses[numItems].date = date;

    numItems++;
}

// Function to print all expense items
void printExpenses(ExpenseItem *expenses, int numItems) {
    printf("\nExpenses:\n");
    for (int i = 0; i < numItems; i++) {
        printf("%s - $%.2f - %d\n", expenses[i].name, expenses[i].amount, expenses[i].date);
    }
}

// Function to sort expense items by date
void sortExpenses(ExpenseItem *expenses, int numItems) {
    for (int i = 0; i < numItems - 1; i++) {
        for (int j = i + 1; j < numItems; j++) {
            if (expenses[i].date > expenses[j].date) {
                ExpenseItem temp = expenses[i];
                expenses[i] = expenses[j];
                expenses[j] = temp;
            }
        }
    }
}

// Function to calculate total expenses for a given month and year
float calculateTotalExpenses(ExpenseItem *expenses, int numItems, int month, int year) {
    float total = 0;
    for (int i = 0; i < numItems; i++) {
        if (expenses[i].date >= (year * 12 + month)) {
            total += expenses[i].amount;
        }
    }
    return total;
}

int main() {
    ExpenseItem expenses[MAX_ITEMS];
    int numItems = 0;

    // Add some expense items
    addExpense(expenses, numItems, "Groceries", 100.50, 20220101);
    addExpense(expenses, numItems, "Rent", 1500.00, 20220105);
    addExpense(expenses, numItems, "Utilities", 200.00, 20220110);

    // Print all expense items
    printExpenses(expenses, numItems);

    // Sort expense items by date
    sortExpenses(expenses, numItems);

    // Print sorted expense items
    printf("\nSorted by date:\n");
    printExpenses(expenses, numItems);

    // Calculate total expenses for January 2022
    float januaryExpenses = calculateTotalExpenses(expenses, numItems, 1, 2022);
    printf("\nTotal expenses for January 2022: $%.2f\n", januaryExpenses);

    return 0;
}