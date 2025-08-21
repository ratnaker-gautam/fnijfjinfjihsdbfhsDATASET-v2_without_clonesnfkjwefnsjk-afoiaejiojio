//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: ephemeral
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LENGTH 50
#define MAX_CATEGORY_LENGTH 20
#define MAX_DATE_LENGTH 20

typedef struct {
    char name[MAX_NAME_LENGTH];
    char category[MAX_CATEGORY_LENGTH];
    char date[MAX_DATE_LENGTH];
    double amount;
} Expense;

int main() {
    int numExpenses = 0;
    Expense expenses[MAX_ITEMS];
    char choice;
    double totalExpenses = 0.0;

    // Initialize expenses array
    for (int i = 0; i < MAX_ITEMS; i++) {
        strcpy(expenses[i].name, "");
        strcpy(expenses[i].category, "");
        strcpy(expenses[i].date, "");
        expenses[i].amount = 0.0;
    }

    do {
        printf("Expense Tracker\n");
        printf("1. Add Expense\n");
        printf("2. View Expenses\n");
        printf("3. View Total Expenses\n");
        printf("4. Exit\n");
        printf("Enter your choice: ");
        scanf("%c", &choice);

        switch (choice) {
            case '1':
                if (numExpenses >= MAX_ITEMS) {
                    printf("Cannot add more expenses.\n");
                } else {
                    printf("Enter expense name: ");
                    scanf("%s", expenses[numExpenses].name);

                    printf("Enter expense category: ");
                    scanf("%s", expenses[numExpenses].category);

                    printf("Enter expense date (dd/mm/yyyy): ");
                    scanf("%s", expenses[numExpenses].date);

                    printf("Enter expense amount: $");
                    scanf("%lf", &expenses[numExpenses].amount);

                    numExpenses++;
                    printf("Expense added.\n");
                }
                break;

            case '2':
                printf("Expenses:\n");
                for (int i = 0; i < numExpenses; i++) {
                    printf("%s - %s - %s - $%.2f\n", expenses[i].name, expenses[i].category, expenses[i].date, expenses[i].amount);
                }
                break;

            case '3':
                for (int i = 0; i < numExpenses; i++) {
                    totalExpenses += expenses[i].amount;
                }
                printf("Total expenses: $%.2f\n", totalExpenses);
                break;

            case '4':
                printf("Exiting program...\n");
                break;

            default:
                printf("Invalid choice.\n");
        }

    } while (choice!= '4');

    return 0;
}