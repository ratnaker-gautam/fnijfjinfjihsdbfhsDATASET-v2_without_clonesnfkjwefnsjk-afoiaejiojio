//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

typedef struct {
    char name[50];
    float amount;
    char category[50];
    int month;
    int day;
    int year;
} expense;

void add_expense(expense *expenses, int num_expenses, char *name, float amount, char *category, int month, int day, int year) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Maximum number of expenses reached.\n");
        return;
    }

    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);
    expenses[num_expenses].month = month;
    expenses[num_expenses].day = day;
    expenses[num_expenses].year = year;

    num_expenses++;
}

void display_expenses(expense *expenses, int num_expenses) {
    if (num_expenses == 0) {
        printf("No expenses added yet.\n");
        return;
    }

    printf("Expense Report\n");
    printf("-----------------\n");
    printf("Name\tAmount\tCategory\tDate\n");

    for (int i = 0; i < num_expenses; i++) {
        printf("%s\t%.2f\t%s\t%d/%d/%d\n", expenses[i].name, expenses[i].amount, expenses[i].category, expenses[i].month, expenses[i].day, expenses[i].year);
    }
}

int main() {
    expense expenses[MAX_EXPENSES];
    int num_expenses = 0;

    add_expense(expenses, num_expenses, "Groceries", 50.00, "Food", 1, 1, 2022);
    add_expense(expenses, num_expenses, "Gas", 30.00, "Transportation", 1, 2, 2022);
    add_expense(expenses, num_expenses, "Rent", 1000.00, "Housing", 1, 1, 2022);
    add_expense(expenses, num_expenses, "Utilities", 150.00, "Bills", 1, 3, 2022);

    display_expenses(expenses, num_expenses);

    return 0;
}