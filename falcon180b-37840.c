//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: scalable
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

struct expense {
    char name[50];
    float amount;
};

int main() {
    int num_expenses = 0;
    struct expense expenses[MAX_EXPENSES];

    // Initialize the expenses array with empty entries
    for (int i = 0; i < MAX_EXPENSES; i++) {
        expenses[i].name[0] = '\0';
        expenses[i].amount = 0.0;
    }

    // Loop until the user decides to quit
    while (1) {
        printf("Enter 1 to add an expense, 2 to view expenses, 3 to update an expense, 4 to delete an expense, or 0 to quit: ");
        scanf("%d", &num_expenses);

        switch (num_expenses) {
        case 1:
            // Add an expense
            printf("Enter the name of the expense: ");
            scanf("%s", expenses[num_expenses].name);
            printf("Enter the amount of the expense: ");
            scanf("%f", &expenses[num_expenses].amount);
            break;

        case 2:
            // View all expenses
            printf("Expenses:\n");
            for (int i = 0; i < num_expenses; i++) {
                printf("%s: $%.2f\n", expenses[i].name, expenses[i].amount);
            }
            break;

        case 3:
            // Update an expense
            printf("Enter the name of the expense to update: ");
            scanf("%s", expenses[num_expenses].name);
            printf("Enter the new amount for %s: ", expenses[num_expenses].name);
            scanf("%f", &expenses[num_expenses].amount);
            break;

        case 4:
            // Delete an expense
            printf("Enter the name of the expense to delete: ");
            scanf("%s", expenses[num_expenses].name);
            expenses[num_expenses].name[0] = '\0';
            expenses[num_expenses].amount = 0.0;
            break;

        case 0:
            // Quit the program
            exit(0);

        default:
            printf("Invalid input. Please try again.\n");
        }

        num_expenses++;
    }

    return 0;
}