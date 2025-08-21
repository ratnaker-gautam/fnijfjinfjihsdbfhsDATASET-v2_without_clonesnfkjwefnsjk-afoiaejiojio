//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <string.h>

#define MAX_EXPENSES 100
#define MAX_CATEGORY_NAME 50

typedef struct expense {
    char category[MAX_CATEGORY_NAME];
    double amount;
    time_t date;
} Expense;

Expense expenses[MAX_EXPENSES];
int num_expenses = 0;

void add_expense() {
    printf("Enter expense category: ");
    scanf("%s", expenses[num_expenses].category);

    printf("Enter expense amount: ");
    scanf("%lf", &expenses[num_expenses].amount);

    time_t now = time(NULL);
    expenses[num_expenses].date = now;

    num_expenses++;
}

void view_expenses() {
    printf("Expense ID\tCategory\tAmount\tDate\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%d\t%s\t%.2lf\t%s\n", i + 1, expenses[i].category, expenses[i].amount, ctime(&expenses[i].date));
    }
}

void search_expenses_by_category(char* category) {
    int found = 0;
    printf("Expense ID\tCategory\tAmount\tDate\n");
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].category, category) == 0) {
            found = 1;
            printf("%d\t%s\t%.2lf\t%s\n", i + 1, expenses[i].category, expenses[i].amount, ctime(&expenses[i].date));
        }
    }
    if (!found) {
        printf("No expenses found for category '%s'\n", category);
    }
}

int main() {
    srand(time(NULL));

    printf("Welcome to the Expense Tracker!\n");
    printf("Please choose an option:\n");
    printf("1. Add expense\n");
    printf("2. View expenses\n");
    printf("3. Search expenses by category\n");
    printf("4. Exit\n");

    int choice;
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            add_expense();
            break;
        case 2:
            view_expenses();
            break;
        case 3:
            char category[MAX_CATEGORY_NAME];
            printf("Enter category to search: ");
            scanf("%s", category);
            search_expenses_by_category(category);
            break;
        case 4:
            printf("Goodbye!\n");
            break;
        default:
            printf("Invalid choice.\n");
    }

    return 0;
}