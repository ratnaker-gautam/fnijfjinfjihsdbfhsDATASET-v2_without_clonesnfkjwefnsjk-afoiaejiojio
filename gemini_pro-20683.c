//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
    char description[50];
    float amount;
    char date[11];
} Expense;

// Declare the array of expenses
Expense expenses[MAX_EXPENSES];

// Declare the number of expenses
int num_expenses = 0;

// Main function
int main() {
    // Initialize the array of expenses
    for (int i = 0; i < MAX_EXPENSES; i++) {
        expenses[i].description[0] = '\0';
        expenses[i].amount = 0.0;
        expenses[i].date[0] = '\0';
    }

    // Get the user's input
    char input[100];
    while (1) {
        printf("Enter an expense (description, amount, date): ");
        fgets(input, sizeof(input), stdin);

        // Check if the user entered "quit"
        if (strcmp(input, "quit\n") == 0) {
            break;
        }

        // Parse the user's input
        char *description = strtok(input, ",");
        char *amount = strtok(NULL, ",");
        char *date = strtok(NULL, "\n");

        // Check if the user entered valid input
        if (description == NULL || amount == NULL || date == NULL) {
            printf("Invalid input\n");
            continue;
        }

        // Add the expense to the array of expenses
        strcpy(expenses[num_expenses].description, description);
        expenses[num_expenses].amount = atof(amount);
        strcpy(expenses[num_expenses].date, date);
        num_expenses++;
    }

    // Print the expenses
    printf("\nExpenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s, %.2f, %s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
    }

    // Calculate the total expenses
    float total_expenses = 0.0;
    for (int i = 0; i < num_expenses; i++) {
        total_expenses += expenses[i].amount;
    }

    // Print the total expenses
    printf("\nTotal expenses: %.2f\n", total_expenses);

    return 0;
}