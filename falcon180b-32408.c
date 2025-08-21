//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORIES 10
#define MAX_NAME_LENGTH 50

typedef struct {
    char name[MAX_NAME_LENGTH];
    float amount;
    int category;
} Expense;

void addExpense(Expense* expenses, int numExpenses, char* name, float amount, int category) {
    if (numExpenses >= MAX_EXPENSES) {
        printf("Error: maximum number of expenses reached.\n");
        return;
    }

    expenses[numExpenses].name[0] = '\0';
    strncpy(expenses[numExpenses].name, name, MAX_NAME_LENGTH - 1);
    expenses[numExpenses].amount = amount;
    expenses[numExpenses].category = category;

    numExpenses++;
}

void printExpenses(Expense* expenses, int numExpenses) {
    for (int i = 0; i < numExpenses; i++) {
        printf("%s: $%.2f (Category %d)\n", expenses[i].name, expenses[i].amount, expenses[i].category);
    }
}

void calculateTotalExpenses(Expense* expenses, int numExpenses, float* total) {
    *total = 0;

    for (int i = 0; i < numExpenses; i++) {
        *total += expenses[i].amount;
    }
}

void calculateExpensesByCategory(Expense* expenses, int numExpenses, int category, float* total) {
    *total = 0;

    for (int i = 0; i < numExpenses; i++) {
        if (expenses[i].category == category) {
            *total += expenses[i].amount;
        }
    }
}

int main() {
    Expense expenses[MAX_EXPENSES];
    int numExpenses = 0;
    float totalExpenses = 0;

    addExpense(expenses, numExpenses, "Groceries", 100.50, 1);
    addExpense(expenses, numExpenses, "Rent", 800.00, 2);
    addExpense(expenses, numExpenses, "Utilities", 150.25, 3);
    addExpense(expenses, numExpenses, "Entertainment", 50.75, 4);

    printExpenses(expenses, numExpenses);

    calculateTotalExpenses(expenses, numExpenses, &totalExpenses);
    printf("Total expenses: $%.2f\n", totalExpenses);

    calculateExpensesByCategory(expenses, numExpenses, 2, &totalExpenses);
    printf("Expenses in category 2 (Utilities): $%.2f\n", totalExpenses);

    return 0;
}