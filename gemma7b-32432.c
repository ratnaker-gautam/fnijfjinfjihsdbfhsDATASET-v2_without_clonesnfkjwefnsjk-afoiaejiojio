//Gemma-7B DATASET v1.0 Category: Expense Tracker ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 10

struct Expense {
    char name[50];
    int amount;
    char category[50];
    struct Expense* next;
};

void addExpense(struct Expense** head) {
    struct Expense* newExpense = malloc(sizeof(struct Expense));
    newExpense->next = NULL;

    printf("Enter expense name: ");
    scanf("%s", newExpense->name);

    printf("Enter expense amount: ");
    scanf("%d", &newExpense->amount);

    printf("Enter expense category: ");
    scanf("%s", newExpense->category);

    if (*head == NULL) {
        *head = newExpense;
    } else {
        (*head)->next = newExpense;
    }
}

void printExpenses(struct Expense* head) {
    struct Expense* currentExpense = head;

    while (currentExpense) {
        printf("Name: %s\n", currentExpense->name);
        printf("Amount: %d\n", currentExpense->amount);
        printf("Category: %s\n", currentExpense->category);
        printf("\n");
        currentExpense = currentExpense->next;
    }
}

int main() {
    struct Expense* head = NULL;

    printf("Welcome to your expense tracker!\n");

    while (1) {
        printf("Enter 1 to add an expense, 2 to print expenses, or 3 to exit: ");
        int choice = scanf("%d");

        switch (choice) {
            case 1:
                addExpense(&head);
                break;
            case 2:
                printExpenses(head);
                break;
            case 3:
                exit(0);
            default:
                printf("Invalid input.\n");
        }
    }

    return 0;
}