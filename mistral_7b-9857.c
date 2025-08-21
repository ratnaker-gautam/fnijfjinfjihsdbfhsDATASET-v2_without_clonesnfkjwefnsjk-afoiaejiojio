//MISTRAL-7B DATASET v1.0 Category: Expense Tracker ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>
#include <alloca.h>

#define MAX_EXPENSES 100
#define MAX_NAME_LEN 50
#define MAX_CATEGORY_LEN 20

typedef struct {
    char name[MAX_NAME_LEN + 1];
    char category[MAX_CATEGORY_LEN + 1];
    float amount;
} Expense;

Expense expenses[MAX_EXPENSES];
int num_expenses = 0;

void initialize_expenses() {
    for (int i = 0; i < MAX_EXPENSES; i++) {
        expenses[i].name[0] = '\0';
        expenses[i].category[0] = '\0';
        expenses[i].amount = 0.0;
    }
}

bool is_expense_valid(const Expense *expense) {
    return !strcmp(expense->name, "") && !strcmp(expense->category, "")
           && expense->amount > 0.0;
}

void add_expense(const char *name, const char *category, float amount) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Error: Cannot add expense. Array is full.\n");
        return;
    }

    Expense *expense = &expenses[num_expenses];

    strncpy(expense->name, name, MAX_NAME_LEN);
    strncpy(expense->category, category, MAX_CATEGORY_LEN);
    expense->amount = amount;

    num_expenses++;
}

void print_expenses() {
    printf("\nExpenses:\n");
    printf("%-20s %-20s %s\n", "Name", "Category", "Amount");

    for (int i = 0; i < num_expenses; i++) {
        printf("%-20s %-20s %7.2f\n", expenses[i].name, expenses[i].category, expenses[i].amount);
    }
}

int main() {
    initialize_expenses();

    add_expense("Groceries", "Food", 50.50);
    add_expense("Gasoline", "Transportation", 35.70);
    add_expense("Rent", "", 1000.00);
    add_expense("Utilities", "Electricity", 75.00);

    Expense expense;
    strcpy(expense.name, "Movies");
    strcpy(expense.category, "Entertainment");
    expense.amount = 15.50;

    if (!is_expense_valid(&expense)) {
        printf("Error: Invalid expense.\n");
        return 1;
    }

    add_expense(expense.name, expense.category, expense.amount);

    print_expenses();

    return 0;
}