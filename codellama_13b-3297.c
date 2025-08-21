//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: Sherlock Holmes
/*
 * Expense Tracker
 *
 * An example C program that tracks expenses using a Sherlock Holmes style approach.
 *
 * Compile with: gcc -o expense_tracker expense_tracker.c
 *
 * Usage: ./expense_tracker
 */

#include <stdio.h>

// Define the expense struct
struct Expense {
  char category[32];
  float amount;
  char date[16];
};

// Define the list of expenses
struct Expense expenses[100];

// Define the total number of expenses
int num_expenses = 0;

// Function to add an expense
void add_expense(char* category, float amount, char* date) {
  // Check if the list is full
  if (num_expenses >= 100) {
    printf("Error: list is full.\n");
    return;
  }

  // Add the expense to the list
  strcpy(expenses[num_expenses].category, category);
  expenses[num_expenses].amount = amount;
  strcpy(expenses[num_expenses].date, date);

  // Increment the number of expenses
  num_expenses++;
}

// Function to print the expenses
void print_expenses() {
  printf("--- Expense Tracker ---\n");
  printf("Category\tAmount\tDate\n");
  for (int i = 0; i < num_expenses; i++) {
    printf("%s\t%f\t%s\n", expenses[i].category, expenses[i].amount, expenses[i].date);
  }
  printf("---------------------\n");
}

int main() {
  // Add some expenses
  add_expense("Groceries", 50.00, "01/01/2023");
  add_expense("Rent", 1500.00, "01/15/2023");
  add_expense("Gas", 30.00, "01/20/2023");

  // Print the expenses
  print_expenses();

  return 0;
}