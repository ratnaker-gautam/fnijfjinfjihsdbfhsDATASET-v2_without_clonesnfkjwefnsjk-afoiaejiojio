//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
  char description[50];
  float amount;
  char date[11];
} Expense;

// Define the function to add an expense
void add_expense(Expense expenses[], int *num_expenses, char *description, float amount, char *date) {
  if (*num_expenses < MAX_EXPENSES) {
    strcpy(expenses[*num_expenses].description, description);
    expenses[*num_expenses].amount = amount;
    strcpy(expenses[*num_expenses].date, date);
    (*num_expenses)++;
  } else {
    printf("Error: Maximum number of expenses reached.\n");
  }
}

// Define the function to print the expenses
void print_expenses(Expense expenses[], int num_expenses) {
  for (int i = 0; i < num_expenses; i++) {
    printf("%s: $%.2f (%s)\n", expenses[i].description, expenses[i].amount, expenses[i].date);
  }
}

// Define the function to get the total expenses
float get_total_expenses(Expense expenses[], int num_expenses) {
  float total = 0;
  for (int i = 0; i < num_expenses; i++) {
    total += expenses[i].amount;
  }
  return total;
}

// Define the main function
int main() {
  // Declare the array of expenses and the number of expenses
  Expense expenses[MAX_EXPENSES];
  int num_expenses = 0;

  // Add some sample expenses
  add_expense(expenses, &num_expenses, "Groceries", 100.00, "2023-01-01");
  add_expense(expenses, &num_expenses, "Rent", 1200.00, "2023-01-05");
  add_expense(expenses, &num_expenses, "Utilities", 200.00, "2023-01-10");
  add_expense(expenses, &num_expenses, "Entertainment", 50.00, "2023-01-15");

  // Print the expenses
  print_expenses(expenses, num_expenses);

  // Get the total expenses
  float total_expenses = get_total_expenses(expenses, num_expenses);

  // Print the total expenses
  printf("Total expenses: $%.2f\n", total_expenses);

  return 0;
}