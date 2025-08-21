//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Linus Torvalds
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define MAX_EXPENSES 10
#define MAX_INCOME 5

typedef struct {
    char name[30];
    float amount;
} expense_t;

typedef struct {
    char name[30];
    float amount;
} income_t;

void add_expense(expense_t *expenses, int num_expenses, char *name, float amount) {
    if (num_expenses >= MAX_EXPENSES) {
        printf("Cannot add more expenses. Limit is %d.\n", MAX_EXPENSES);
        return;
    }

    strcpy(expenses[num_expenses].name, name);
    expenses[num_expenses].amount = amount;
    num_expenses++;
}

void add_income(income_t *incomes, int num_incomes, char *name, float amount) {
    if (num_incomes >= MAX_INCOME) {
        printf("Cannot add more incomes. Limit is %d.\n", MAX_INCOME);
        return;
    }

    strcpy(incomes[num_incomes].name, name);
    incomes[num_incomes].amount = amount;
    num_incomes++;
}

int main() {
    expense_t expenses[MAX_EXPENSES];
    income_t incomes[MAX_INCOME];
    int num_expenses = 0, num_incomes = 0;
    float total_expenses = 0, total_incomes = 0;

    add_income(incomes, num_incomes, "Salary", 5000);
    add_income(incomes, num_incomes, "Side Hustle", 1000);

    add_expense(expenses, num_expenses, "Rent", 2000);
    add_expense(expenses, num_expenses, "Groceries", 500);
    add_expense(expenses, num_expenses, "Utilities", 300);
    add_expense(expenses, num_expenses, "Transportation", 200);
    add_expense(expenses, num_expenses, "Entertainment", 100);

    for (int i = 0; i < num_expenses; i++) {
        total_expenses += expenses[i].amount;
    }

    for (int i = 0; i < num_incomes; i++) {
        total_incomes += incomes[i].amount;
    }

    printf("Total Expenses: $%.2f\n", total_expenses);
    printf("Total Incomes: $%.2f\n", total_incomes);

    return 0;
}