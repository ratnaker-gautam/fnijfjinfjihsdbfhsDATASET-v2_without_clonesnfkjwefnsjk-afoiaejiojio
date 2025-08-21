//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>

void main()
{
    int num_expenses = 0;
    char **expenses = NULL;

    // Allocate memory for expenses
    expenses = malloc(sizeof(char *) * 10);
    if (expenses == NULL)
    {
        printf("Error allocating memory for expenses.\n");
        exit(1);
    }

    // Loop to collect expenses
    while (1)
    {
        char expense[20];
        int amount;

        printf("Enter expense name: ");
        scanf("%s", expense);

        printf("Enter expense amount: ");
        scanf("%d", &amount);

        // Add expense to the array
        expenses[num_expenses++] = malloc(sizeof(char) * (strlen(expense) + 1));
        if (expenses[num_expenses - 1] == NULL)
        {
            printf("Error allocating memory for expense.\n");
            exit(1);
        }
        strcpy(expenses[num_expenses - 1], expense);
        expenses[num_expenses - 1] = malloc(sizeof(int) * 1);
        if (expenses[num_expenses - 1] == NULL)
        {
            printf("Error allocating memory for expense amount.\n");
            exit(1);
        }
        *((int *)expenses[num_expenses - 1]) = amount;

        // Check if the user wants to continue
        char continue_char;
        printf("Do you want to enter another expense? (Y/N): ");
        scanf("%c", &continue_char);

        if (continue_char == 'N')
        {
            break;
        }
    }

    // Calculate total expense
    int total_expense = 0;
    for (int i = 0; i < num_expenses; i++)
    {
        total_expense += *(int *)expenses[i];
    }

    // Print total expense
    printf("Total expense: $%d\n", total_expense);

    // Free memory
    for (int i = 0; i < num_expenses; i++)
    {
        free(expenses[i]);
    }
    free(expenses);

    return 0;
}