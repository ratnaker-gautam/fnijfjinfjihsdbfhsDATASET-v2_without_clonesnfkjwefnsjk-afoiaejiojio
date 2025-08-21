//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: modular
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent an expense
typedef struct {
  char* name;
  float amount;
  char* date;
} Expense;

// Function to add an expense
void add_expense(Expense* expenses, int* num_expenses, char* name, float amount, char* date) {
  // Add a new expense to the array of expenses
  expenses[*num_expenses].name = name;
  expenses[*num_expenses].amount = amount;
  expenses[*num_expenses].date = date;
  (*num_expenses)++;
}

// Function to remove an expense
void remove_expense(Expense* expenses, int* num_expenses, int index) {
  // Remove the expense at the given index
  if (index < *num_expenses) {
    for (int i = index; i < *num_expenses - 1; i++) {
      expenses[i] = expenses[i + 1];
    }
    (*num_expenses)--;
  }
}

// Function to calculate the total amount spent
float total_amount(Expense* expenses, int num_expenses) {
  float total = 0;
  for (int i = 0; i < num_expenses; i++) {
    total += expenses[i].amount;
  }
  return total;
}

// Function to print the expenses
void print_expenses(Expense* expenses, int num_expenses) {
  for (int i = 0; i < num_expenses; i++) {
    printf("%s: %f (%s)\n", expenses[i].name, expenses[i].amount, expenses[i].date);
  }
}

int main() {
  // Initialize the array of expenses
  Expense expenses[100];
  int num_expenses = 0;

  // Add some expenses
  add_expense(expenses, &num_expenses, "Groceries", 100.00, "2022-03-15");
  add_expense(expenses, &num_expenses, "Rent", 1500.00, "2022-03-15");
  add_expense(expenses, &num_expenses, "Gas", 25.00, "2022-03-15");

  // Remove an expense
  remove_expense(expenses, &num_expenses, 0);

  // Calculate the total amount spent
  float total = total_amount(expenses, num_expenses);

  // Print the expenses
  print_expenses(expenses, num_expenses);

  // Print the total amount
  printf("Total amount spent: %f\n", total);

  return 0;
}