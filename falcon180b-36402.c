//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: realistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ITEMS 100
#define MAX_NAME_LEN 50
#define MAX_DESC_LEN 100

typedef struct {
    char name[MAX_NAME_LEN];
    char description[MAX_DESC_LEN];
    float amount;
} expense;

void add_expense(expense *expenses, int *num_expenses) {
    printf("Enter expense name: ");
    scanf("%s", expenses[*num_expenses].name);

    printf("Enter expense description: ");
    scanf("%s", expenses[*num_expenses].description);

    printf("Enter expense amount: ");
    scanf("%f", &expenses[*num_expenses].amount);

    (*num_expenses)++;
}

void view_expenses(expense *expenses, int num_expenses) {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%d. %s - $%.2f\n", i+1, expenses[i].name, expenses[i].amount);
    }
}

void search_expense(expense *expenses, int num_expenses, char *query) {
    int matches = 0;

    printf("Search results:\n");
    for (int i = 0; i < num_expenses; i++) {
        if (strstr(expenses[i].name, query) || strstr(expenses[i].description, query)) {
            printf("%d. %s - $%.2f\n", i+1, expenses[i].name, expenses[i].amount);
            matches++;
        }
    }

    if (matches == 0) {
        printf("No results found.\n");
    }
}

int main() {
    expense expenses[MAX_ITEMS];
    int num_expenses = 0;

    add_expense(expenses, &num_expenses);

    while (num_expenses > 0) {
        printf("What would you like to do?\n");
        printf("1. Add expense\n");
        printf("2. View expenses\n");
        printf("3. Search expenses\n");
        printf("4. Exit\n");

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
                char query[MAX_NAME_LEN];
                printf("Enter search query: ");
                scanf("%s", query);
                search_expense(expenses, num_expenses, query);
                break;
            case 4:
                printf("Exiting...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}