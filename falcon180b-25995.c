//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 50

typedef struct {
    char name[50];
    float amount;
    int category;
} Expense;

void addExpense(Expense expenses[], int numExpenses, char* name, float amount, int category) {
    if (numExpenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    strcpy(expenses[numExpenses].name, name);
    expenses[numExpenses].amount = amount;
    expenses[numExpenses].category = category;
    numExpenses++;
}

void printExpenses(Expense expenses[], int numExpenses) {
    for (int i = 0; i < numExpenses; i++) {
        printf("%s - $%.2f - %d\n", expenses[i].name, expenses[i].amount, expenses[i].category);
    }
}

void printExpenseTotal(Expense expenses[], int numExpenses, int category) {
    float total = 0;

    for (int i = 0; i < numExpenses; i++) {
        if (expenses[i].category == category) {
            total += expenses[i].amount;
        }
    }

    printf("Total expenses for category %d: $%.2f\n", category, total);
}

int main() {
    Expense expenses[MAX_EXPENSES];
    int numExpenses = 0;

    addExpense(expenses, numExpenses, "Groceries", 50.00, 1);
    addExpense(expenses, numExpenses, "Rent", 1000.00, 2);
    addExpense(expenses, numExpenses, "Utilities", 150.00, 3);
    addExpense(expenses, numExpenses, "Entertainment", 75.00, 4);

    printf("All expenses:\n");
    printExpenses(expenses, numExpenses);

    printf("\nTotal expenses for category 1 (Groceries):\n");
    printExpenseTotal(expenses, numExpenses, 1);

    printf("\nTotal expenses for category 2 (Rent):\n");
    printExpenseTotal(expenses, numExpenses, 2);

    printf("\nTotal expenses for category 3 (Utilities):\n");
    printExpenseTotal(expenses, numExpenses, 3);

    printf("\nTotal expenses for category 4 (Entertainment):\n");
    printExpenseTotal(expenses, numExpenses, 4);

    return 0;
}