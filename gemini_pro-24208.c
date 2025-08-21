//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    double balance;
} account_t;

typedef struct {
    char *name;
    double income;
    double expenses;
} budget_t;

int main() {
    // Define some accounts
    account_t accounts[] = {
        {"Checking", 1000.00},
        {"Savings", 2000.00},
        {"Credit Card", -500.00}
    };

    // Define some budgets
    budget_t budgets[] = {
        {"Groceries", 300.00, 200.00},
        {"Entertainment", 100.00, 50.00},
        {"Transportation", 200.00, 100.00}
    };

    // Calculate the total balance
    double total_balance = 0.00;
    for (int i = 0; i < sizeof(accounts) / sizeof(account_t); i++) {
        total_balance += accounts[i].balance;
    }

    // Print the total balance
    printf("Total Balance: $%.2f\n", total_balance);

    // Calculate the total income
    double total_income = 0.00;
    for (int i = 0; i < sizeof(budgets) / sizeof(budget_t); i++) {
        total_income += budgets[i].income;
    }

    // Calculate the total expenses
    double total_expenses = 0.00;
    for (int i = 0; i < sizeof(budgets) / sizeof(budget_t); i++) {
        total_expenses += budgets[i].expenses;
    }

    // Calculate the total savings
    double total_savings = total_income - total_expenses;

    // Print the total savings
    printf("Total Savings: $%.2f\n", total_savings);

    return 0;
}