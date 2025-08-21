//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_CATEGORIES 10
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    double amount;
} expense_t;

void add_expense(expense_t *expenses, int num_expenses, char *name, double amount) {
    if (num_expenses >= MAX_CATEGORIES) {
        printf("Error: Too many categories!\n");
        exit(1);
    }
    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    num_expenses++;
}

void print_expenses(expense_t *expenses, int num_expenses) {
    printf("Expenses:\n");
    for (int i = 0; i < num_expenses; i++) {
        printf("%s: $%.2f\n", expenses[i].name, expenses[i].amount);
    }
}

double get_expense_amount(expense_t *expenses, int num_expenses, char *name) {
    for (int i = 0; i < num_expenses; i++) {
        if (strcmp(expenses[i].name, name) == 0) {
            return expenses[i].amount;
        }
    }
    printf("Error: Expense not found!\n");
    exit(1);
}

void main() {
    expense_t expenses[MAX_CATEGORIES];
    int num_expenses = 0;

    add_expense(expenses, num_expenses, "Food", 200.50);
    add_expense(expenses, num_expenses, "Rent", 800.00);
    add_expense(expenses, num_expenses, "Utilities", 150.75);
    add_expense(expenses, num_expenses, "Entertainment", 100.00);

    print_expenses(expenses, num_expenses);

    double food_amount = get_expense_amount(expenses, num_expenses, "Food");
    double rent_amount = get_expense_amount(expenses, num_expenses, "Rent");
    double utilities_amount = get_expense_amount(expenses, num_expenses, "Utilities");
    double entertainment_amount = get_expense_amount(expenses, num_expenses, "Entertainment");

    printf("Total Expenses:\n");
    printf("Food: $%.2f\n", food_amount);
    printf("Rent: $%.2f\n", rent_amount);
    printf("Utilities: $%.2f\n", utilities_amount);
    printf("Entertainment: $%.2f\n", entertainment_amount);
    printf("Total: $%.2f\n", food_amount + rent_amount + utilities_amount + entertainment_amount);
}