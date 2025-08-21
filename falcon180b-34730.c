//Falcon-180B DATASET v1.0 Category: Expense Tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ITEMS 1000
#define MAX_CATEGORIES 100
#define MAX_DESCRIPTION_LENGTH 100

typedef struct {
    char description[MAX_DESCRIPTION_LENGTH];
    float amount;
    char category[MAX_CATEGORIES];
} expense_t;

void add_expense(expense_t expenses[], int num_expenses, char* description, float amount, char* category) {
    if (num_expenses >= MAX_ITEMS) {
        printf("ERROR: Cannot add more expenses.\n");
        return;
    }
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    strcpy(expenses[num_expenses].category, category);
    num_expenses++;
}

void print_expenses(expense_t expenses[], int num_expenses) {
    if (num_expenses == 0) {
        printf("No expenses.\n");
        return;
    }
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s - $%.2f - %s\n", expenses[i].description, expenses[i].amount, expenses[i].category);
    }
}

void delete_expense(expense_t expenses[], int num_expenses, int index) {
    if (index >= num_expenses || index < 0) {
        printf("ERROR: Invalid expense index.\n");
        return;
    }
    for (int i = index; i < num_expenses - 1; i++) {
        expenses[i] = expenses[i+1];
    }
    num_expenses--;
}

void main() {
    expense_t expenses[MAX_ITEMS];
    int num_expenses = 0;

    add_expense(expenses, num_expenses, "Lunch", 10.50, "Food");
    add_expense(expenses, num_expenses, "Gas", 25.75, "Transportation");
    add_expense(expenses, num_expenses, "Rent", 900.00, "Housing");
    add_expense(expenses, num_expenses, "Utilities", 150.00, "Housing");
    add_expense(expenses, num_expenses, "Groceries", 75.00, "Food");

    print_expenses(expenses, num_expenses);

    delete_expense(expenses, num_expenses, 2);

    print_expenses(expenses, num_expenses);

    return 0;
}