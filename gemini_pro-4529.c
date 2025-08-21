//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
  char description[50];  // Description of the expense
  float amount;          // Amount of the expense
  char date[11];         // Date of the expense (in the format "YYYY-MM-DD")
} Expense;

// Function to add an expense to the list of expenses
void add_expense(Expense *expenses, int *num_expenses, char *description, float amount, char *date) {
  // Check if the number of expenses has reached the maximum
  if (*num_expenses >= MAX_EXPENSES) {
    printf("Error: Maximum number of expenses reached.\n");
    return;
  }

  // Copy the expense data into the list of expenses
  strcpy(expenses[*num_expenses].description, description);
  expenses[*num_expenses].amount = amount;
  strcpy(expenses[*num_expenses].date, date);

  // Increment the number of expenses
  (*num_expenses)++;
}

// Function to print the list of expenses
void print_expenses(Expense *expenses, int num_expenses) {
  // Print the header
  printf("Expenses:\n");

  // Print each expense
  for (int i = 0; i < num_expenses; i++) {
    printf("%s\t%.2f\t%s\n", expenses[i].description, expenses[i].amount, expenses[i].date);
  }
}

// Function to get the total amount of expenses
float get_total_expenses(Expense *expenses, int num_expenses) {
  // Initialize the total amount to 0
  float total_expenses = 0;

  // Add up the amount of each expense
  for (int i = 0; i < num_expenses; i++) {
    total_expenses += expenses[i].amount;
  }

  // Return the total amount
  return total_expenses;
}

// Main function
int main() {
  // Create an array of expenses
  Expense expenses[MAX_EXPENSES];

  // Initialize the number of expenses to 0
  int num_expenses = 0;

  // Add some sample expenses to the list
  add_expense(expenses, &num_expenses, "Groceries", 100.00, "2023-01-01");
  add_expense(expenses, &num_expenses, "Rent", 1200.00, "2023-01-05");
  add_expense(expenses, &num_expenses, "Utilities", 150.00, "2023-01-10");
  add_expense(expenses, &num_expenses, "Entertainment", 50.00, "2023-01-15");

  // Print the list of expenses
  print_expenses(expenses, num_expenses);

  // Get the total amount of expenses
  float total_expenses = get_total_expenses(expenses, num_expenses);

  // Print the total amount of expenses
  printf("Total expenses: %.2f\n", total_expenses);

  return 0;
}