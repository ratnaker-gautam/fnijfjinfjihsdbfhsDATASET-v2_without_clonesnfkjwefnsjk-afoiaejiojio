//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: scalable
// C Expense Tracker Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

// Structure to represent an expense
typedef struct {
  char *description;
  float amount;
} Expense;

// Function to add an expense
void add_expense(Expense *expense) {
  // Add the expense to the list
  expense->description = "Some description";
  expense->amount = 100.0;
}

// Function to calculate the total amount spent
float calculate_total(Expense *expenses, int num_expenses) {
  float total = 0;
  for (int i = 0; i < num_expenses; i++) {
    total += expenses[i].amount;
  }
  return total;
}

// Function to print the expenses
void print_expenses(Expense *expenses, int num_expenses) {
  for (int i = 0; i < num_expenses; i++) {
    printf("%s: $%.2f\n", expenses[i].description, expenses[i].amount);
  }
}

int main() {
  // Initialize the list of expenses
  Expense expenses[10];
  int num_expenses = 0;

  // Add some expenses
  add_expense(&expenses[num_expenses++]);
  add_expense(&expenses[num_expenses++]);
  add_expense(&expenses[num_expenses++]);

  // Calculate the total amount spent
  float total = calculate_total(expenses, num_expenses);

  // Print the expenses
  print_expenses(expenses, num_expenses);

  // Print the total amount spent
  printf("Total amount spent: $%.2f\n", total);

  return 0;
}