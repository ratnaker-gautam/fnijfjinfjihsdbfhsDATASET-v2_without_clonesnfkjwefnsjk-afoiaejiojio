//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 50
#define MAX_NAME_LEN 50
#define MAX_CATEGORIES 10

typedef struct {
    char name[MAX_NAME_LEN];
    float amount;
    char category[MAX_NAME_LEN];
} Expense;

void initExpenses(Expense expenses[MAX_EXPENSES]) {
    for (int i = 0; i < MAX_EXPENSES; i++) {
        expenses[i].amount = 0.0;
        strcpy(expenses[i].name, "");
        strcpy(expenses[i].category, "");
    }
}

int getNextEmptyExpense(Expense expenses[MAX_EXPENSES]) {
    for (int i = 0; i < MAX_EXPENSES; i++) {
        if (expenses[i].name[0] == '\0') {
            return i;
        }
    }
    return -1;
}

void printExpenses(Expense expenses[MAX_EXPENSES]) {
    printf("Expenses:\n");
    printf("--------------------------------------------------------\n");
    for (int i = 0; i < MAX_EXPENSES; i++) {
        if (expenses[i].name[0] != '\0') {
            printf("%s | %s | %.2f\n", expenses[i].name, expenses[i].category, expenses[i].amount);
        }
    }
    printf("--------------------------------------------------------\n");
}

int main() {
    Expense expenses[MAX_EXPENSES];
    int choice, categoryIndex = 0;
    char name[MAX_NAME_LEN], category[MAX_NAME_LEN];
    float amount;

    initExpenses(expenses);

    while (1) {
        printf("\nExpense Tracker\n");
        printf("1. Add Expense\n");
        printf("2. Print Expenses\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter expense name: ");
                scanf("%s", name);
                printf("Enter expense amount: ");
                scanf("%f", &amount);
                printf("Enter expense category: ");
                scanf("%s", category);

                int index = getNextEmptyExpense(expenses);
                if (index == -1) {
                    printf("Maximum number of expenses reached.\n");
                } else {
                    strcpy(expenses[index].name, name);
                    strcpy(expenses[index].category, category);
                    expenses[index].amount = amount;
                }
                break;
            case 2:
                printExpenses(expenses);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}