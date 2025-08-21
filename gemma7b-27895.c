//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: safe
#include <stdio.h>
#include <stdlib.h>

#define MAX 10

typedef struct PersonalFinance
{
    char name[20];
    int age;
    double income;
    double expense;
    double netWorth;
} PersonalFinance;

int main()
{
    PersonalFinance pf[MAX];

    // Initialize the PersonalFinance structure
    for (int i = 0; i < MAX; i++)
    {
        pf[i].name[0] = '\0';
        pf[i].age = 0;
        pf[i].income = 0.0;
        pf[i].expense = 0.0;
        pf[i].netWorth = 0.0;
    }

    // Get the number of personal finance records
    int numRecords = 0;

    // Loop until the user enters a non-negative number
    while (numRecords < 0)
    {
        printf("Enter the number of personal finance records you want to enter: ");
        scanf("%d", &numRecords);

        if (numRecords < 0)
        {
            printf("Invalid input. Please enter a non-negative number: ");
        }
    }

    // Create the personal finance records
    for (int i = 0; i < numRecords; i++)
    {
        // Get the personal finance record information
        printf("Enter the name of the person: ");
        scanf("%s", pf[i].name);

        printf("Enter the age of the person: ");
        scanf("%d", &pf[i].age);

        printf("Enter the income of the person: ");
        scanf("%lf", &pf[i].income);

        printf("Enter the expense of the person: ");
        scanf("%lf", &pf[i].expense);

        // Calculate the net worth of the person
        pf[i].netWorth = pf[i].income - pf[i].expense;
    }

    // Print the personal finance records
    printf("Here are your personal finance records:\n");

    for (int i = 0; i < numRecords; i++)
    {
        printf("Name: %s\n", pf[i].name);
        printf("Age: %d\n", pf[i].age);
        printf("Income: %.2lf\n", pf[i].income);
        printf("Expense: %.2lf\n", pf[i].expense);
        printf("Net Worth: %.2lf\n", pf[i].netWorth);
        printf("\n");
    }

    return 0;
}