//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[20];
    float amount;
    char category[20];
} Expense;

void add_expense(Expense *expenses, int *num_expenses, char *name, float amount, char *category) {
    if (*num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    strcpy(expenses[*num_expenses].name, name);
    expenses[*num_expenses].amount = amount;
    strcpy(expenses[*num_expenses].category, category);

    (*num_expenses)++;
}

void display_expenses(Expense *expenses, int num_expenses) {
    printf("Expenses:\n");
    printf("Name\tAmount\tCategory\n");

    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%.2f\t%s\n", expenses[i].name, expenses[i].amount, expenses[i].category);
    }
}

int main() {
    Expense expenses[MAX_EXPENSES];
    int num_expenses = 0;
    char category_name[20];

    printf("Enter categories (max %d):\n", MAX_CATEGORIES);
    for (int i = 0; i < MAX_CATEGORIES; i++) {
        scanf("%s", category_name);
        add_expense(expenses, &num_expenses, "", 0, category_name);
    }

    while (1) {
        printf("1. Add expense\n2. Display expenses\n3. Exit\n");
        int choice;
        scanf("%d", &choice);

        switch (choice) {
        case 1:
            char name[20];
            float amount;
            char category[20];

            printf("Enter name of expense: ");
            scanf("%s", name);

            printf("Enter amount of expense: ");
            scanf("%f", &amount);

            printf("Enter category of expense: ");
            scanf("%s", category);

            add_expense(expenses, &num_expenses, name, amount, category);
            break;

        case 2:
            display_expenses(expenses, num_expenses);
            break;

        case 3:
            exit(0);

        default:
            printf("Invalid choice.\n");
        }
    }

    return 0;
}