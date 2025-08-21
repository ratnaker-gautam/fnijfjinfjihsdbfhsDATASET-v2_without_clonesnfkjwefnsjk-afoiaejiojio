//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    double amount;
    char category[50];
} expense;

// Function to add an expense
void add_expense(expense expenses[], int num_expenses, char name[], double amount, char category[]) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);

    num_expenses++;
}

// Function to display all expenses
void display_expenses(expense expenses[], int num_expenses) {
    printf("Name\tAmount\tCategory\n");

    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%.2f\t%s\n", expenses[i].name, expenses[i].amount, expenses[i].category);
    }
}

// Function to display expenses by category
void display_expenses_by_category(expense expenses[], int num_expenses, char category[]) {
    printf("Name\tAmount\n");

    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            printf("%s\t%.2f\n", expenses[i].name, expenses[i].amount);
        }
    }
}

int main() {
    expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    add_expense(expenses, num_expenses, "Groceries", 100.50, "Food");
    add_expense(expenses, num_expenses, "Rent", 1000.00, "Housing");
    add_expense(expenses, num_expenses, "Electricity Bill", 200.00, "Utilities");
    add_expense(expenses, num_expenses, "Internet Bill", 75.00, "Utilities");
    add_expense(expenses, num_expenses, "Gas Bill", 50.00, "Utilities");
    add_expense(expenses, num_expenses, "Clothing", 150.00, "Shopping");

    printf("All Expenses:\n");
    display_expenses(expenses, num_expenses);

    printf("\nExpenses by Category (Food):\n");
    display_expenses_by_category(expenses, num_expenses, "Food");

    return 0;
}