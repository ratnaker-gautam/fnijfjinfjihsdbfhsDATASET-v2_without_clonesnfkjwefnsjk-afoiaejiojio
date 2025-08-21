//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: funny
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    char *name;
    int amount;
} expense_t;

int main() {
    // Welcome the user to the expense tracker
    printf("*****************************************************************************\n");
    printf("*                                                                           *\n");
    printf("*                Welcome to the World's Most Hilarious Expense Tracker!        *\n");
    printf("*                                                                           *\n");
    printf("*****************************************************************************\n\n");

    // Get the user's name
    char name[50];
    printf("Before we start, what's your name, my penny-pinching friend? ");
    scanf("%s", name);

    // Create an array to store the user's expenses
    expense_t expenses[100];
    int num_expenses = 0;

    // Get the user's expenses
    int choice = 0;
    while (choice != 4) {
        printf("\nWhat would you like to do, %s?\n", name);
        printf("1. Add an expense\n");
        printf("2. View your expenses\n");
        printf("3. Delete an expense\n");
        printf("4. Quit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Get the expense name
                char expense_name[50];
                printf("What did you spend your hard-earned cash on, you extravagant soul? ");
                scanf("%s", expense_name);

                // Get the expense amount
                int expense_amount;
                printf("How much did you blow, my frugal comrade? ");
                scanf("%d", &expense_amount);

                // Add the expense to the array
                expenses[num_expenses].name = expense_name;
                expenses[num_expenses].amount = expense_amount;
                num_expenses++;

                printf("Your expense has been recorded, you spendthrift!\n");
                break;

            case 2:
                // Print the expenses
                if (num_expenses == 0) {
                    printf("You haven't spent a dime yet, you miser!\n");
                } else {
                    printf("Here's a list of your frivolous expenses:\n");
                    for (int i = 0; i < num_expenses; i++) {
                        printf("%d. %s: %d\n", i + 1, expenses[i].name, expenses[i].amount);
                    }
                }
                break;

            case 3:
                // Get the expense number
                int expense_number;
                printf("Which expense would you like to delete, you cheapskate? ");
                scanf("%d", &expense_number);

                // Delete the expense
                for (int i = expense_number - 1; i < num_expenses; i++) {
                    expenses[i] = expenses[i + 1];
                }
                num_expenses--;

                printf("Your expense has been deleted, you tightwad!\n");
                break;

            case 4:
                // Quit the program
                printf("So long, and thanks for all the fish, %s!\n", name);
                break;

            default:
                printf("Invalid choice, you nincompoop!\n");
        }
    }

    return 0;
}