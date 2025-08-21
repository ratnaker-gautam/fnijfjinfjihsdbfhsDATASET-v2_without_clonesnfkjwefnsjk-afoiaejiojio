//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: complete
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

struct expense {
    char category[50];
    char description[100];
    double amount;
    int date;
};

int main() {
    int num_expenses = 0;
    struct expense expenses[MAX_EXPENSES];

    // Initialize expenses
    for (int i = 0; i < MAX_EXPENSES; i++) {
        expenses[i].category[0] = '\0';
        expenses[i].description[0] = '\0';
        expenses[i].amount = 0;
        expenses[i].date = 0;
    }

    // Main menu
    while (1) {
        printf("Expense Tracker\n");
        printf("1. Add expense\n");
        printf("2. View expenses\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            add_expense(expenses, &num_expenses);
            break;
        case 2:
            view_expenses(expenses, num_expenses);
            break;
        case 3:
            exit(0);
        default:
            printf("Invalid choice!\n");
        }
    }

    return 0;
}

void add_expense(struct expense *expenses, int *num_expenses) {
    printf("Enter expense category: ");
    scanf("%s", expenses[*num_expenses].category);

    printf("Enter expense description: ");
    scanf("%s", expenses[*num_expenses].description);

    printf("Enter expense amount: ");
    scanf("%lf", &expenses[*num_expenses].amount);

    printf("Enter expense date (dd/mm/yyyy): ");
    scanf("%d/%d/%d", &expenses[*num_expenses].date);

    (*num_expenses)++;
}

void view_expenses(struct expense *expenses, int num_expenses) {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s - %s - $%.2f - %d\n", expenses[i].category, expenses[i].description, expenses[i].amount, expenses[i].date);
    }
}