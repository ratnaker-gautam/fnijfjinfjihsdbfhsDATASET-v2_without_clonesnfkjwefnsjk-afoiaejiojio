//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>

void main()
{
    // Declare variables
    int total_expenses = 0;
    char category[20];
    float expense_amount;

    // Create a loop to get expense details from the user
    while (1)
    {
        // Get the expense category
        printf("Enter the expense category: ");
        scanf("%s", category);

        // Get the expense amount
        printf("Enter the expense amount: ");
        scanf("%f", &expense_amount);

        // Calculate the total expense
        total_expenses += expense_amount;

        // Check if the user wants to continue
        char continue_yn;
        printf("Do you want to continue? (Y/N): ");
        scanf("%c", &continue_yn);

        // If the user does not want to continue, break out of the loop
        if (continue_yn == 'N')
        {
            break;
        }
    }

    // Print the total expenses
    printf("Total expenses: $%.2f", total_expenses);

    // Calculate the average expense
    float average_expense = total_expenses / 3;

    // Print the average expense
    printf("Average expense: $%.2f", average_expense);

    // Thank the user
    printf("Thank you for using the expense tracker!");

    return 0;
}