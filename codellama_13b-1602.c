//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_EXPENSES 100

struct Expense {
  char category[50];
  char description[100];
  float amount;
};

struct ExpenseTracker {
  int num_expenses;
  struct Expense expenses[MAX_EXPENSES];
};

void print_expense(struct Expense expense) {
  printf("Category: %s\n", expense.category);
  printf("Description: %s\n", expense.description);
  printf("Amount: %.2f\n\n", expense.amount);
}

void add_expense(struct ExpenseTracker *tracker, char *category, char *description, float amount) {
  if (tracker->num_expenses >= MAX_EXPENSES) {
    printf("Expense tracker is full. Unable to add more expenses.\n");
    return;
  }

  struct Expense new_expense;
  strcpy(new_expense.category, category);
  strcpy(new_expense.description, description);
  new_expense.amount = amount;

  tracker->expenses[tracker->num_expenses] = new_expense;
  tracker->num_expenses++;
}

void print_expenses(struct ExpenseTracker *tracker) {
  for (int i = 0; i < tracker->num_expenses; i++) {
    print_expense(tracker->expenses[i]);
  }
}

int main() {
  struct ExpenseTracker tracker;
  tracker.num_expenses = 0;

  add_expense(&tracker, "Food", "Lunch at the restaurant", 15.99);
  add_expense(&tracker, "Groceries", "Buy milk and eggs", 20.00);
  add_expense(&tracker, "Entertainment", "Go to the movies", 10.00);

  print_expenses(&tracker);

  return 0;
}