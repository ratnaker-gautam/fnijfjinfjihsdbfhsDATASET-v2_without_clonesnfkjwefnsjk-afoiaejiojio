//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: funny
#include <stdio.h>
#include <stdlib.h>

int main()
{
    // Define a structure to store financial data
    struct FinancialData
    {
        char name[20];
        int age;
        double income;
        double expenses;
    };

    // Create an array of financial data structures
    struct FinancialData data[3] =
    {
        {"Mr. Moneybags", 30, 50000, 20000},
        {"Ms. Frugal", 25, 30000, 10000},
        {"Mr. Cheapskate", 40, 20000, 5000}
    };

    // Print the financial data for each person
    for (int i = 0; i < 3; i++)
    {
        printf("Name: %s, Age: %d, Income: $%.2lf, Expenses: $%.2lf\n", data[i].name, data[i].age, data[i].income, data[i].expenses);
    }

    // Calculate the total income and expenses for the group
    double totalIncome = 0;
    double totalExpenses = 0;
    for (int i = 0; i < 3; i++)
    {
        totalIncome += data[i].income;
        totalExpenses += data[i].expenses;
    }

    // Print the total income and expenses
    printf("Total Income: $%.2lf\n", totalIncome);
    printf("Total Expenses: $%.2lf\n", totalExpenses);

    // Calculate the net worth for each person
    double netWorth[3];
    for (int i = 0; i < 3; i++)
    {
        netWorth[i] = totalIncome - totalExpenses;
    }

    // Print the net worth for each person
    for (int i = 0; i < 3; i++)
    {
        printf("Net Worth: $%.2lf\n", netWorth[i]);
    }

    return 0;
}