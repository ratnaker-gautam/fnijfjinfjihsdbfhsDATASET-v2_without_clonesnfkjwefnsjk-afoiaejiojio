//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: relaxed
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_LENGTH 1000

typedef struct {
    char category[MAX_LENGTH];
    double amount;
    time_t date;
} Expense;

void add_expense(Expense* expenses, int* count) {
    char category[MAX_LENGTH];
    double amount;
    time_t date;

    printf("Enter expense category: ");
    scanf("%s", category);

    printf("Enter expense amount: ");
    scanf("%lf", &amount);

    printf("Enter expense date (YYYY-MM-DD): ");
    scanf("%s", category);

    strptime(category, "%Y-%m-%d", &date);

    (*count)++;
    realloc(expenses, (*count) * sizeof(Expense));

    strcpy(expenses[*count - 1].category, category);
    expenses[*count - 1].amount = amount;
    expenses[*count - 1].date = date;
}

void display_expenses(Expense* expenses, int count) {
    printf("\nExpenses:\n");
    printf("==========\n");

    for (int i = 0; i < count; i++) {
        printf("%s - $%.2lf - %s\n", expenses[i].category, expenses[i].amount, ctime(&expenses[i].date));
    }
}

int main() {
    Expense* expenses = NULL;
    int count = 0;

    add_expense(expenses, &count);
    add_expense(expenses, &count);
    add_expense(expenses, &count);

    display_expenses(expenses, count);

    free(expenses);
    return 0;
}