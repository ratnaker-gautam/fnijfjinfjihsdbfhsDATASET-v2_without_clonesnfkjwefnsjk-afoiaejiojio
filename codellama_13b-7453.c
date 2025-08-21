//Code Llama-13B DATASET v1.0 Category: Expense Tracker ; Style: Donald Knuth
/*
 * Donald Knuth Expense Tracker
 *
 * Author: [Your Name]
 * Date: [Date]
 *
 * A program that tracks expenses and categorizes them based on the Knuth System
 */

#include <stdio.h>

// Define the Knuth System
#define KNUTH_SYSTEM

// Define the expense categories
#define FOOD 1
#define GROCERIES 2
#define ENTERTAINMENT 3
#define TRAVEL 4
#define OTHER 5

// Define the expense structure
typedef struct {
  int category;
  float amount;
} Expense;

// Define the expense tracker
Expense expenses[5];

// Function to add an expense
void add_expense(int category, float amount) {
  // Check if the expense is within the limits
  if (category < 1 || category > 5) {
    printf("Invalid expense category\n");
    return;
  }

  // Add the expense to the tracker
  expenses[category - 1].category = category;
  expenses[category - 1].amount = amount;
}

// Function to calculate the total expenses
float calculate_total() {
  float total = 0;
  for (int i = 0; i < 5; i++) {
    total += expenses[i].amount;
  }
  return total;
}

// Function to print the expense tracker
void print_expense_tracker() {
  printf("Expense Tracker:\n");
  for (int i = 0; i < 5; i++) {
    printf("  Category %d: %.2f\n", expenses[i].category, expenses[i].amount);
  }
  printf("Total: %.2f\n", calculate_total());
}

int main() {
  // Add some expenses
  add_expense(FOOD, 10.50);
  add_expense(GROCERIES, 50.00);
  add_expense(ENTERTAINMENT, 20.00);
  add_expense(TRAVEL, 100.00);
  add_expense(OTHER, 50.00);

  // Print the expense tracker
  print_expense_tracker();

  return 0;
}