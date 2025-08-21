//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: multivariable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    double balance;
} account;

typedef struct {
    char *name;
    double income;
    double expenses;
} budget;

int main() {
    // Create an array of accounts
    account accounts[] = {
        {"Checking", 1000.00},
        {"Savings", 2000.00},
        {"Investment", 3000.00}
    };

    // Create an array of budgets
    budget budgets[] = {
        {"Food", 200.00, 100.00},
        {"Housing", 500.00, 300.00},
        {"Transportation", 300.00, 200.00},
        {"Entertainment", 100.00, 50.00},
        {"Other", 100.00, 50.00}
    };

    // Print the accounts
    printf("Accounts:\n");
    for (int i = 0; i < sizeof(accounts) / sizeof(account); i++) {
        printf("  %s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }

    // Print the budgets
    printf("\nBudgets:\n");
    for (int i = 0; i < sizeof(budgets) / sizeof(budget); i++) {
        printf("  %s: $%.2f (income), $%.2f (expenses)\n", budgets[i].name, budgets[i].income, budgets[i].expenses);
    }

    // Calculate the total balance
    double total_balance = 0.00;
    for (int i = 0; i < sizeof(accounts) / sizeof(account); i++) {
        total_balance += accounts[i].balance;
    }

    // Calculate the total income
    double total_income = 0.00;
    for (int i = 0; i < sizeof(budgets) / sizeof(budget); i++) {
        total_income += budgets[i].income;
    }

    // Calculate the total expenses
    double total_expenses = 0.00;
    for (int i = 0; i < sizeof(budgets) / sizeof(budget); i++) {
        total_expenses += budgets[i].expenses;
    }

    // Print the financial summary
    printf("\nFinancial Summary:\n");
    printf("  Total balance: $%.2f\n", total_balance);
    printf("  Total income: $%.2f\n", total_income);
    printf("  Total expenses: $%.2f\n", total_expenses);

    return 0;
}