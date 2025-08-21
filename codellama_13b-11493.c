//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_NAME_LEN 50
#define MAX_BUDGET_AMOUNT 1000000
#define MAX_EXPENSES 100

struct Expense {
  char name[MAX_NAME_LEN];
  double amount;
};

struct Budget {
  double total_income;
  double total_expenses;
  double remaining_budget;
  struct Expense expenses[MAX_EXPENSES];
};

void print_expenses(struct Budget budget) {
  printf("Total Income: %.2lf\n", budget.total_income);
  printf("Total Expenses: %.2lf\n", budget.total_expenses);
  printf("Remaining Budget: %.2lf\n", budget.remaining_budget);
  for (int i = 0; i < MAX_EXPENSES; i++) {
    struct Expense expense = budget.expenses[i];
    if (expense.amount != 0) {
      printf("  - %s: %.2lf\n", expense.name, expense.amount);
    }
  }
}

void add_expense(struct Budget *budget, char *name, double amount) {
  for (int i = 0; i < MAX_EXPENSES; i++) {
    if (budget->expenses[i].amount == 0) {
      strcpy(budget->expenses[i].name, name);
      budget->expenses[i].amount = amount;
      budget->total_expenses += amount;
      budget->remaining_budget -= amount;
      return;
    }
  }
}

void remove_expense(struct Budget *budget, char *name) {
  for (int i = 0; i < MAX_EXPENSES; i++) {
    if (strcmp(budget->expenses[i].name, name) == 0) {
      budget->expenses[i].amount = 0;
      budget->total_expenses -= budget->expenses[i].amount;
      budget->remaining_budget += budget->expenses[i].amount;
      return;
    }
  }
}

int main() {
  struct Budget budget;
  budget.total_income = 100000;
  budget.total_expenses = 0;
  budget.remaining_budget = budget.total_income - budget.total_expenses;

  add_expense(&budget, "Rent", 5000);
  add_expense(&budget, "Food", 3000);
  add_expense(&budget, "Transportation", 1000);
  add_expense(&budget, "Entertainment", 2000);

  remove_expense(&budget, "Rent");

  print_expenses(budget);

  return 0;
}