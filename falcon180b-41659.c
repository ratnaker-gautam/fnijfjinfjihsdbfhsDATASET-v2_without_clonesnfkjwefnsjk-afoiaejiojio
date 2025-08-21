//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_CATEGORIES 10
#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    int amount;
    char category[50];
} expense;

void add_expense(expense *expenses, int *num_expenses, char *name, int amount, char *category) {
    if (*num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    strcpy(expenses[*num_expenses].name, name);
    expenses[*num_expenses].amount = amount;
    strcpy(expenses[*num_expenses].category, category);

    (*num_expenses)++;
}

void print_expenses(expense *expenses, int num_expenses) {
    printf("Name\tAmount\tCategory\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%d\t%s\n", expenses[i].name, expenses[i].amount, expenses[i].category);
    }
}

int main() {
    int num_categories = 0;
    char categories[MAX_CATEGORIES][50];
    int num_expenses = 0;
    expense expenses[MAX_EXPENSES];

    printf("Welcome to the Expense Tracker 3000!\n");

    while (true) {
        printf("\nChoose an option:\n");
        printf("1. Add expense\n");
        printf("2. Print expenses\n");
        printf("3. Add category\n");
        printf("4. Quit\n");

        int choice;
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                char name[50];
                int amount;
                char category[50];

                printf("Enter expense name: ");
                scanf("%s", name);

                printf("Enter expense amount: ");
                scanf("%d", &amount);

                printf("Enter expense category (leave blank for none): ");
                scanf("%s", category);

                if (strlen(category) == 0) {
                    category[0] = '\0';
                }

                add_expense(expenses, &num_expenses, name, amount, category);
                break;

            case 2:
                print_expenses(expenses, num_expenses);
                break;

            case 3:
                printf("Enter new category name: ");
                scanf("%s", categories[num_categories]);
                num_categories++;
                break;

            case 4:
                exit(0);

            default:
                printf("Invalid option.\n");
        }
    }

    return 0;
}