//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

// structure to store expense information
typedef struct {
    char category[50];
    double amount;
    char date[20];
} Expense;

// function to add an expense
void add_expense(Expense expenses[], int num_expenses, char* category, double amount, char* date) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    strcpy(expenses[num_expenses].category, category);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].date, date);

    num_expenses++;
}

// function to display all expenses
void display_expenses(Expense expenses[], int num_expenses) {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s - $%.2f - %s\n", expenses[i].category, expenses[i].amount, expenses[i].date);
    }
}

// main function
int main() {
    Expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    // add some sample expenses
    add_expense(expenses, num_expenses, "Groceries", 50.00, "2021-01-01");
    add_expense(expenses, num_expenses, "Rent", 1000.00, "2021-01-15");
    add_expense(expenses, num_expenses, "Utilities", 75.00, "2021-02-01");

    // display all expenses
    display_expenses(expenses, num_expenses);

    return 0;
}