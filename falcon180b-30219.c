//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>

#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    float amount;
    char category[50];
    char date[20];
} expense;

void addExpense(expense* expenses, int numExpenses, char* name, float amount, char* category, char* date) {
    if (numExpenses >= MAX_EXPENSES) {
        printf("Error: Maximum expenses reached\n");
        exit(1);
    }
    strcpy(expenses[numExpenses].name, name);
    expenses[numExpenses].amount = amount;
    strcpy(expenses[numExpenses].category, category);
    strcpy(expenses[numExpenses].date, date);
    numExpenses++;
}

void printExpenses(expense* expenses, int numExpenses) {
    printf("\nExpenses:\n");
    printf("Name\tAmount\tCategory\tDate\n");
    for (int i = 0; i < numExpenses; i++) {
        printf("%s\t%.2f\t%s\t%s\n", expenses[i].name, expenses[i].amount, expenses[i].category, expenses[i].date);
    }
}

void calculateTotalExpenses(expense* expenses, int numExpenses, char* category) {
    float totalExpenses = 0;
    int count = 0;
    for (int i = 0; i < numExpenses; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            totalExpenses += expenses[i].amount;
            count++;
        }
    }
    if (count == 0) {
        printf("No expenses found in category '%s'\n", category);
    } else {
        printf("Total expenses in category '%s': $%.2f\n", category, totalExpenses);
    }
}

int main() {
    expense expenses[MAX_EXPENSES];
    int numExpenses = 0;

    addExpense(expenses, numExpenses, "Groceries", 50.00, "Food", "2022-01-01");
    addExpense(expenses, numExpenses, "Gas", 30.00, "Transportation", "2022-01-02");
    addExpense(expenses, numExpenses, "Rent", 1000.00, "Housing", "2022-01-03");
    addExpense(expenses, numExpenses, "Clothes", 75.00, "Shopping", "2022-01-04");

    printExpenses(expenses, numExpenses);

    calculateTotalExpenses(expenses, numExpenses, "Food");
    calculateTotalExpenses(expenses, numExpenses, "Shopping");

    return 0;
}