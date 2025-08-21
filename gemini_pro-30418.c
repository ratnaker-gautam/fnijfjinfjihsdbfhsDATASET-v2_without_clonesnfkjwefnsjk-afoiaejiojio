//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: irregular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef struct
{
    char *name;
    double amount;
    double interest;
    int years;
} account_t;

typedef struct
{
    char *name;
    double amount;
    double return_rate;
    int years;
} investment_t;

typedef struct
{
    char *name;
    double amount;
    double goal;
    int years;
} goal_t;

typedef struct
{
    char *name;
    double income;
    double expenses;
    double debt;
} budget_t;

int main()
{
    // Create an array of accounts
    account_t accounts[] =
    {
        { "Checking", 1000.0, 0.01, 1 },
        { "Savings", 5000.0, 0.02, 5 },
        { "Money Market", 10000.0, 0.03, 10 }
    };

    // Create an array of investments
    investment_t investments[] =
    {
        { "Stocks", 10000.0, 0.10, 10 },
        { "Bonds", 5000.0, 0.05, 5 },
        { "Mutual Funds", 15000.0, 0.08, 10 }
    };

    // Create an array of goals
    goal_t goals[] =
    {
        { "Down Payment", 20000.0, 200000.0, 10 },
        { "Retirement", 100000.0, 1000000.0, 30 },
        { "Emergency Fund", 5000.0, 10000.0, 1 }
    };

    // Create a budget
    budget_t budget =
    {
        "My Budget",
        5000.0,
        2500.0,
        1000.0
    };

    // Print the accounts
    printf("Accounts:\n");
    for (int i = 0; i < sizeof(accounts) / sizeof(accounts[0]); i++)
    {
        printf("\t%s: $%.2f (%.2f%% interest, %d years)\n", accounts[i].name, accounts[i].amount, accounts[i].interest * 100, accounts[i].years);
    }

    // Print the investments
    printf("Investments:\n");
    for (int i = 0; i < sizeof(investments) / sizeof(investments[0]); i++)
    {
        printf("\t%s: $%.2f (%.2f%% return, %d years)\n", investments[i].name, investments[i].amount, investments[i].return_rate * 100, investments[i].years);
    }

    // Print the goals
    printf("Goals:\n");
    for (int i = 0; i < sizeof(goals) / sizeof(goals[0]); i++)
    {
        printf("\t%s: $%.2f / $%.2f (%d years)\n", goals[i].name, goals[i].amount, goals[i].goal, goals[i].years);
    }

    // Print the budget
    printf("Budget:\n");
    printf("\tIncome: $%.2f\n", budget.income);
    printf("\tExpenses: $%.2f\n", budget.expenses);
    printf("\tDebt: $%.2f\n", budget.debt);

    return 0;
}