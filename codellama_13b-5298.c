//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: peaceful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define EXPENSE_COUNT 10

typedef struct {
    char name[100];
    float amount;
    time_t date;
} Expense;

void addExpense(Expense *expenses, int *count, char *name, float amount) {
    if (*count >= EXPENSE_COUNT) {
        printf("Expense limit reached.\n");
        return;
    }

    strcpy(expenses[*count].name, name);
    expenses[*count].amount = amount;
    expenses[*count].date = time(NULL);

    (*count)++;
}

void displayExpenses(Expense *expenses, int count) {
    printf("Total expenses: %d\n", count);

    for (int i = 0; i < count; i++) {
        printf("%s - $%.2f\n", expenses[i].name, expenses[i].amount);
    }
}

int main() {
    Expense expenses[EXPENSE_COUNT];
    int count = 0;

    addExpense(expenses, &count, "Grocery", 100.50);
    addExpense(expenses, &count, "Rent", 1200.00);
    addExpense(expenses, &count, "Coffee", 2.50);
    addExpense(expenses, &count, "Books", 50.00);
    addExpense(expenses, &count, "Toys", 25.00);
    addExpense(expenses, &count, "Gas", 20.00);
    addExpense(expenses, &count, "Taxes", 100.00);
    addExpense(expenses, &count, "Insurance", 100.00);
    addExpense(expenses, &count, "Entertainment", 50.00);
    addExpense(expenses, &count, "Gifts", 100.00);

    displayExpenses(expenses, count);

    return 0;
}