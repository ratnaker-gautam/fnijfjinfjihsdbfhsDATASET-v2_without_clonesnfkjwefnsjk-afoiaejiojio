//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct expense {
    char *category;
    double amount;
    char *date;
    char *description;
} expense;

int main() {
    // Create an array of expenses
    expense expenses[100];

    // Initialize the expenses array
    for (int i = 0; i < 100; i++) {
        expenses[i].category = NULL;
        expenses[i].amount = 0.0;
        expenses[i].date = NULL;
        expenses[i].description = NULL;
    }

    // Get the number of expenses from the user
    int num_expenses;
    printf("How many expenses would you like to track? ");
    scanf("%d", &num_expenses);

    // Get the details of each expense from the user
    for (int i = 0; i < num_expenses; i++) {
        printf("\nExpense %d:\n", i + 1);

        // Get the category of the expense
        char category[50];
        printf("Category: ");
        scanf("%s", category);

        // Allocate memory for the category string
        expenses[i].category = malloc(strlen(category) + 1);
        strcpy(expenses[i].category, category);

        // Get the amount of the expense
        double amount;
        printf("Amount: ");
        scanf("%lf", &amount);

        // Store the amount in the expense struct
        expenses[i].amount = amount;

        // Get the date of the expense
        char date[11];
        printf("Date (YYYY-MM-DD): ");
        scanf("%s", date);

        // Allocate memory for the date string
        expenses[i].date = malloc(strlen(date) + 1);
        strcpy(expenses[i].date, date);

        // Get the description of the expense
        char description[100];
        printf("Description: ");
        scanf("%s", description);

        // Allocate memory for the description string
        expenses[i].description = malloc(strlen(description) + 1);
        strcpy(expenses[i].description, description);
    }

    // Print a summary of the expenses
    printf("\nSummary of expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s: $%.2f (%s) - %s\n", expenses[i].category, expenses[i].amount, expenses[i].date, expenses[i].description);
    }

    // Free the memory allocated for the expenses
    for (int i = 0; i < num_expenses; i++) {
        free(expenses[i].category);
        free(expenses[i].date);
        free(expenses[i].description);
    }

    return 0;
}