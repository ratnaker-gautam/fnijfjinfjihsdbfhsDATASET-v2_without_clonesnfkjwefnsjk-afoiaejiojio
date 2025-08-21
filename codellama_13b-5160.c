//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: Alan Turing
/*
 * Expense Tracker
 *
 * A program to track expenses in a C-like language.
 */

#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#define MAX_EXPENSES 10

// Structure to represent an expense
typedef struct {
  char description[100];
  float amount;
} Expense;

// Function to add an expense
void addExpense(Expense* expenses, int* numExpenses, char* description, float amount) {
  if (*numExpenses < MAX_EXPENSES) {
    strcpy(expenses[*numExpenses].description, description);
    expenses[*numExpenses].amount = amount;
    (*numExpenses)++;
  } else {
    printf("Maximum number of expenses reached.\n");
  }
}

// Function to display the expenses
void displayExpenses(Expense* expenses, int numExpenses) {
  int i;
  printf("Expenses:\n");
  for (i = 0; i < numExpenses; i++) {
    printf("%s: %f\n", expenses[i].description, expenses[i].amount);
  }
}

// Function to calculate the total expenses
float calculateTotal(Expense* expenses, int numExpenses) {
  int i;
  float total = 0.0f;
  for (i = 0; i < numExpenses; i++) {
    total += expenses[i].amount;
  }
  return total;
}

int main() {
  Expense expenses[MAX_EXPENSES];
  int numExpenses = 0;

  // Add some expenses
  addExpense(expenses, &numExpenses, "Groceries", 20.50f);
  addExpense(expenses, &numExpenses, "Rent", 1000.00f);
  addExpense(expenses, &numExpenses, "Coffee", 2.75f);

  // Display the expenses
  displayExpenses(expenses, numExpenses);

  // Calculate the total expenses
  float total = calculateTotal(expenses, numExpenses);
  printf("Total expenses: %f\n", total);

  return 0;
}