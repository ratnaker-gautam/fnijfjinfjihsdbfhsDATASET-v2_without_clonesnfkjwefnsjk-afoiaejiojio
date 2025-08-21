//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_EXPENSES 100
#define EXPENSE_NAME_SIZE 50
#define EXPENSE_AMOUNT_SIZE 10

typedef struct Expense {
    char name[EXPENSE_NAME_SIZE];
    float amount;
} Expense;

void initializeExpenses(Expense expenses[MAX_EXPENSES]) {
    for (int i = 0; i < MAX_EXPENSES; i++) {
        strcpy(expenses[i].name, "");
        expenses[i].amount = 0.0;
    }
}

void printExpenses(Expense expenses[MAX_EXPENSES]) {
    printf("\nExpenses:\n");
    for (int i = 0; i < MAX_EXPENSES; i++) {
        if (strlen(expenses[i].name) > 0) {
            printf("%s: %.2f\n", expenses[i].name, expenses[i].amount);
        }
    }
}

int addExpense(Expense *expenses, char *name, float amount) {
    for (int i = 0; i < MAX_EXPENSES; i++) {
        if (strlen(expenses[i].name) == 0) {
            strcpy(expenses[i].name, name);
            expenses[i].amount += amount;
            return i;
        }
    }
    return -1;
}

int main() {
    Expense expenses[MAX_EXPENSES];
    initializeExpenses(expenses);

    char name[EXPENSE_NAME_SIZE];
    float amount;
    int index;

    while (1) {
        printf("\nExpense tracker\n"
               "1. Add expense\n"
               "2. Display expenses\n"
               "3. Quit\n"
               "Enter your choice: ");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter expense name: ");
                scanf("%s", name);
                name[strlen(name) - 1] = '\0'; // Remove newline character
                printf("Enter expense amount: ");
                scanf("%f", &amount);

                index = addExpense(expenses, name, amount);
                if (index == -1) {
                    printf("Maximum number of expenses reached.\n");
                }
                break;

            case 2:
                printExpenses(expenses);
                break;

            case 3:
                printf("Quitting...\n");
                exit(0);

            default:
                printf("Invalid choice.\n");
                break;
        }
    }

    return 0;
}