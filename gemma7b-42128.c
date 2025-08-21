//Gemma-7B DATASET v1.0 Category: Personal Finance Planner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>

void FinancialFumble(int **budget, int **savings, int **expenses, char **name);

int main()
{
    int **budget = NULL;
    int **savings = NULL;
    int **expenses = NULL;
    char **name = NULL;

    FinancialFumble(&budget, &savings, &expenses, &name);

    return 0;
}

void FinancialFumble(int **budget, int **savings, int **expenses, char **name)
{
    *budget = malloc(sizeof(int) * 3);
    *savings = malloc(sizeof(int) * 3);
    *expenses = malloc(sizeof(int) * 3);
    *name = malloc(sizeof(char) * 20);

    printf("Please enter your name: ");
    scanf("%s", *name);

    printf("Welcome, %s, let's create your financial plan!", *name);

    printf("What is your monthly income? ");
    scanf("%d", &(*budget)[0]);

    printf("What are your monthly savings? ");
    scanf("%d", &(*savings)[0]);

    printf("What are your monthly expenses? ");
    scanf("%d", &(*expenses)[0]);

    CalculateFinancialPlan(*budget, *savings, *expenses, *name);
}

void CalculateFinancialPlan(int budget, int savings, int expenses, char *name)
{
    int remaining = budget - savings - expenses;

    printf("Hello, %s, here's your financial plan:**\n", name);

    printf("Your monthly income is: $%d\n", budget);
    printf("Your monthly savings are: $%d\n", savings);
    printf("Your monthly expenses are: $%d\n", expenses);
    printf("Your remaining balance is: $%d\n", remaining);
}