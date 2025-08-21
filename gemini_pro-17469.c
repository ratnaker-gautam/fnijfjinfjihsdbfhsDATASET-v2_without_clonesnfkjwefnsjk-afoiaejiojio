//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: puzzling
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    char *name;
    double amount;
} expense;

typedef struct {
    char *name;
    double income;
} income;

typedef struct {
    expense *expenses;
    int num_expenses;
    income *incomes;
    int num_incomes;
} budget;

int main() {
    // Initialize budget
    budget my_budget;
    my_budget.expenses = NULL;
    my_budget.num_expenses = 0;
    my_budget.incomes = NULL;
    my_budget.num_incomes = 0;

    // Add expenses
    expense expense1 = {"Rent", 1000.00};
    expense expense2 = {"Groceries", 200.00};
    expense expense3 = {"Entertainment", 100.00};
    add_expense(&my_budget, expense1);
    add_expense(&my_budget, expense2);
    add_expense(&my_budget, expense3);

    // Add incomes
    income income1 = {"Salary", 3000.00};
    income income2 = {"Investments", 500.00};
    add_income(&my_budget, income1);
    add_income(&my_budget, income2);

    // Print budget
    print_budget(&my_budget);

    // Free memory
    free_budget(&my_budget);

    return 0;
}

void add_expense(budget *budget, expense expense) {
    budget->expenses = realloc(budget->expenses, (budget->num_expenses + 1) * sizeof(expense));
    budget->expenses[budget->num_expenses] = expense;
    budget->num_expenses++;
}

void add_income(budget *budget, income income) {
    budget->incomes = realloc(budget->incomes, (budget->num_incomes + 1) * sizeof(income));
    budget->incomes[budget->num_incomes] = income;
    budget->num_incomes++;
}

void print_budget(budget *budget) {
    printf("Expenses:\n");
    for (int i = 0; i < budget->num_expenses; i++) {
        printf("  %s: $%.2f\n", budget->expenses[i].name, budget->expenses[i].amount);
    }

    printf("Incomes:\n");
    for (int i = 0; i < budget->num_incomes; i++) {
        printf("  %s: $%.2f\n", budget->incomes[i].name, budget->incomes[i].income);
    }
}

void free_budget(budget *budget) {
    for (int i = 0; i < budget->num_expenses; i++) {
        free(budget->expenses[i].name);
    }
    free(budget->expenses);

    for (int i = 0; i < budget->num_incomes; i++) {
        free(budget->incomes[i].name);
    }
    free(budget->incomes);
}