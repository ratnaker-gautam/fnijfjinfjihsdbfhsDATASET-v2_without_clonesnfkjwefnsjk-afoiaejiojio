//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *description;
    float amount;
} Expense;

int main() {
    // Create an array of expenses
    Expense expenses[100];

    // Initialize the expenses array
    for (int i = 0; i < 100; i++) {
        expenses[i].description = NULL;
        expenses[i].amount = 0.0;
    }

    // Get the number of expenses from the user
    int numExpenses;
    printf("How many expenses would you like to track? ");
    scanf("%d", &numExpenses);

    // Get the details of each expense from the user
    for (int i = 0; i < numExpenses; i++) {
        printf("Enter the description of expense %d: ", i + 1);
        char *description = malloc(100);
        scanf("%s", description);
        expenses[i].description = description;

        printf("Enter the amount of expense %d: ", i + 1);
        float amount;
        scanf("%f", &amount);
        expenses[i].amount = amount;
    }

    // Calculate the total amount of expenses
    float totalAmount = 0.0;
    for (int i = 0; i < numExpenses; i++) {
        totalAmount += expenses[i].amount;
    }

    // Print the total amount of expenses
    printf("Total amount of expenses: $%.2f\n", totalAmount);

    // Free the memory allocated for the expenses array
    for (int i = 0; i < numExpenses; i++) {
        free(expenses[i].description);
    }

    return 0;
}