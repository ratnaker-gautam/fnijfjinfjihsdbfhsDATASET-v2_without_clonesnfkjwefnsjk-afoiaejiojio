//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: dynamic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int num_expenses = 0;
    char **expenses = NULL;
    float **amounts = NULL;

    // Allocate memory for expenses and amounts arrays
    expenses = malloc(sizeof(char *) * 10);
    amounts = malloc(sizeof(float *) * 10);

    // Loop to get the number of expenses
    printf("Enter the number of expenses: ");
    scanf("%d", &num_expenses);

    // Resize the arrays if necessary
    if (num_expenses > 10)
    {
        expenses = realloc(expenses, sizeof(char *) * num_expenses);
        amounts = realloc(amounts, sizeof(float *) * num_expenses);
    }

    // Get the expense details
    for (int i = 0; i < num_expenses; i++)
    {
        printf("Enter the expense name: ");
        expenses[i] = malloc(20);
        scanf("%s", expenses[i]);

        printf("Enter the expense amount: ");
        amounts[i] = malloc(10);
        scanf("%f", amounts[i]);
    }

    // Print the expense details
    printf("Here is your expense list:\n");
    for (int i = 0; i < num_expenses; i++)
    {
        printf("Expense name: %s\n", expenses[i]);
        printf("Expense amount: %.2f\n", amounts[i]);
    }

    // Free the memory allocated for expenses and amounts arrays
    for (int i = 0; i < num_expenses; i++)
    {
        free(expenses[i]);
        free(amounts[i]);
    }

    free(expenses);
    free(amounts);

    return 0;
}