//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses
#define MAX_EXPENSES 100

// Define the maximum length of an expense description
#define MAX_DESCRIPTION_LENGTH 100

// Define the structure of an expense
typedef struct {
  char description[MAX_DESCRIPTION_LENGTH];
  float amount;
  char date[11];  // "YYYY-MM-DD"
} Expense;

// Declare the array of expenses
Expense expenses[MAX_EXPENSES];

// Declare the number of expenses
int num_expenses = 0;

// Get the current date
void get_date(char *date) {
  time_t t = time(NULL);
  struct tm *tm = localtime(&t);
  strftime(date, 11, "%Y-%m-%d", tm);
}

// Add an expense
void add_expense(char *description, float amount) {
  if (num_expenses < MAX_EXPENSES) {
    strcpy(expenses[num_expenses].description, description);
    expenses[num_expenses].amount = amount;
    get_date(expenses[num_expenses].date);
    num_expenses++;
  } else {
    printf("Error: Too many expenses.\n");
  }
}

// Print the expenses
void print_expenses() {
  for (int i = 0; i < num_expenses; i++) {
    printf("%s: %f (%s)\n", expenses[i].description, expenses[i].amount, expenses[i].date);
  }
}

// Get the total expenses
float get_total_expenses() {
  float total = 0;
  for (int i = 0; i < num_expenses; i++) {
    total += expenses[i].amount;
  }
  return total;
}

// Get the average expense
float get_average_expense() {
  float total = get_total_expenses();
  return total / num_expenses;
}

// Get the maximum expense
float get_max_expense() {
  float max = 0;
  for (int i = 0; i < num_expenses; i++) {
    if (expenses[i].amount > max) {
      max = expenses[i].amount;
    }
  }
  return max;
}

// Get the minimum expense
float get_min_expense() {
  float min = 0;
  for (int i = 0; i < num_expenses; i++) {
    if (expenses[i].amount < min) {
      min = expenses[i].amount;
    }
  }
  return min;
}

// Main function
int main() {
  // Add some expenses
  add_expense("Rent", 1000);
  add_expense("Groceries", 200);
  add_expense("Gas", 100);
  add_expense("Entertainment", 50);
  add_expense("Other", 50);

  // Print the expenses
  print_expenses();

  // Get the total expenses
  printf("Total expenses: %f\n", get_total_expenses());

  // Get the average expense
  printf("Average expense: %f\n", get_average_expense());

  // Get the maximum expense
  printf("Maximum expense: %f\n", get_max_expense());

  // Get the minimum expense
  printf("Minimum expense: %f\n", get_min_expense());

  return 0;
}