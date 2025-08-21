//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

struct Expense {
  char category[20];
  double amount;
};

struct ExpenseTracker {
  int num_expenses;
  struct Expense expenses[MAX_EXPENSES];
};

void print_expense_tracker(struct ExpenseTracker* tracker) {
  int i;
  for (i = 0; i < tracker->num_expenses; i++) {
    printf("Category: %s\n", tracker->expenses[i].category);
    printf("Amount: %.2f\n", tracker->expenses[i].amount);
    printf("\n");
  }
}

int main() {
  struct ExpenseTracker tracker;
  tracker.num_expenses = 0;

  // Add expenses
  add_expense(&tracker, "Groceries", 100.0);
  add_expense(&tracker, "Transportation", 20.0);
  add_expense(&tracker, "Entertainment", 50.0);

  // Print expense tracker
  print_expense_tracker(&tracker);

  return 0;
}

void add_expense(struct ExpenseTracker* tracker, char* category, double amount) {
  if (tracker->num_expenses >= MAX_EXPENSES) {
    printf("Error: Maximum number of expenses reached.\n");
    return;
  }

  strcpy(tracker->expenses[tracker->num_expenses].category, category);
  tracker->expenses[tracker->num_expenses].amount = amount;
  tracker->num_expenses++;
}