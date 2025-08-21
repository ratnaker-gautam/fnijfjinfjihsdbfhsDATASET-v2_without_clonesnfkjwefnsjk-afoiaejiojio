//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: shocked
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    double amount;
} expense;

int main() {
    // Declare an array of expenses.
    expense expenses[100];

    // Initialize the expenses array.
    for (int i = 0; i < 100; i++) {
        expenses[i].name = NULL;
        expenses[i].amount = 0.0;
    }

    // Get the number of expenses from the user.
    int num_expenses;
    printf("How many expenses do you want to track? ");
    scanf("%d", &num_expenses);

    // Get the details of each expense from the user.
    for (int i = 0; i < num_expenses; i++) {
        char name[100];
        double amount;

        printf("Enter the name of expense %d: ", i + 1);
        scanf("%s", name);

        printf("Enter the amount of expense %d: ", i + 1);
        scanf("%lf", &amount);

        // Allocate memory for the expense name.
        expenses[i].name = malloc(strlen(name) + 1);

        // Copy the expense name into the allocated memory.
        strcpy(expenses[i].name, name);

        // Set the expense amount.
        expenses[i].amount = amount;
    }

    // Print the expenses.
    printf("\nYour expenses are:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s: $%.2f\n", expenses[i].name, expenses[i].amount);
    }

    // Free the memory allocated for the expense names.
    for (int i = 0; i < num_expenses; i++) {
        free(expenses[i].name);
    }

    return 0;
}