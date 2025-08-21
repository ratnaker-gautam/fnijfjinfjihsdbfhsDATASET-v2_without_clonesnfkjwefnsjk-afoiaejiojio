//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: active
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Declare variables
    int num_expenses = 0;
    char category[20];
    float expense_amount;

    // Create an array to store expenses
    float expenses[100];

    // Loop to get expenses
    while (1)
    {
        // Get the expense category
        printf("Enter the expense category: ");
        scanf("%s", category);

        // Get the expense amount
        printf("Enter the expense amount: ");
        scanf("%f", &expense_amount);

        // Add the expense to the array
        expenses[num_expenses++] = expense_amount;

        // Check if the user wants to continue
        printf("Do you want to continue? (Y/N): ");
        char continue_yn;
        scanf("%c", &continue_yn);

        // If the user does not want to continue, break out of the loop
        if (continue_yn == 'N')
            break;
    }

    // Calculate the total expense
    float total_expense = 0;
    for (int i = 0; i < num_expenses; i++)
    {
        total_expense += expenses[i];
    }

    // Print the total expense
    printf("Total expense: $%.2f\n", total_expense);

    // Free the memory allocated for the array
    free(expenses);

    return 0;
}