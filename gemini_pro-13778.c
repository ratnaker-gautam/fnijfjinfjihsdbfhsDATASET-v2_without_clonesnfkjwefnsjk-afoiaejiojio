//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 100

// Define the structure of an expense
typedef struct {
  char description[50];  // Description of the expense
  float amount;         // Amount of the expense
  int category;         // Category of the expense (e.g., food, entertainment, etc.)
  int date;             // Date of the expense (in the format YYYYMMDD)
} Expense;

// Define the array of expenses
Expense expenses[MAX_EXPENSES];

// Define the number of expenses that have been tracked
int num_expenses = 0;

// Function to add an expense to the array
void add_expense(char *description, float amount, int category, int date) {
  // Check if the array is full
  if (num_expenses == MAX_EXPENSES) {
    printf("Error: The array of expenses is full.\n");
    return;
  }

  // Add the expense to the array
  strcpy(expenses[num_expenses].description, description);
  expenses[num_expenses].amount = amount;
  expenses[num_expenses].category = category;
  expenses[num_expenses].date = date;

  // Increment the number of expenses
  num_expenses++;
}

// Function to print the expenses in the array
void print_expenses() {
  // Print the header
  printf("Expenses:\n");
  printf("======================================================================================================================================\n");
  printf("%-5s %-50s %-10s %-15s %-15s\n", "ID", "Description", "Amount", "Category", "Date");
  printf("--------------------------------------------------------------------------------------------------------------------------------------\n");

  // Print the expenses
  for (int i = 0; i < num_expenses; i++) {
    printf("%-5d %-50s %-10.2f %-15d %-15d\n", i + 1, expenses[i].description, expenses[i].amount, expenses[i].category, expenses[i].date);
  }

  // Print the footer
  printf("======================================================================================================================================\n");
}

// Function to get the total amount of expenses
float get_total_expenses() {
  float total = 0;

  // Calculate the total amount of expenses
  for (int i = 0; i < num_expenses; i++) {
    total += expenses[i].amount;
  }

  return total;
}

// Function to get the average amount of expenses
float get_average_expenses() {
  float average = 0;

  // Calculate the average amount of expenses
  if (num_expenses > 0) {
    average = get_total_expenses() / num_expenses;
  }

  return average;
}

// Function to get the maximum amount of expenses
float get_max_expenses() {
  float max = 0;

  // Calculate the maximum amount of expenses
  for (int i = 0; i < num_expenses; i++) {
    if (expenses[i].amount > max) {
      max = expenses[i].amount;
    }
  }

  return max;
}

// Function to get the minimum amount of expenses
float get_min_expenses() {
  float min = 0;

  // Calculate the minimum amount of expenses
  for (int i = 0; i < num_expenses; i++) {
    if (expenses[i].amount < min) {
      min = expenses[i].amount;
    }
  }

  return min;
}

// Main function
int main() {
  // Add some sample expenses to the array
  add_expense("Food", 10.00, 1, 20230101);
  add_expense("Entertainment", 20.00, 2, 20230102);
  add_expense("Transportation", 30.00, 3, 20230103);
  add_expense("Shopping", 40.00, 4, 20230104);
  add_expense("Other", 50.00, 5, 20230105);

  // Print the expenses
  print_expenses();

  // Get the total amount of expenses
  float total_expenses = get_total_expenses();
  printf("Total expenses: %.2f\n", total_expenses);

  // Get the average amount of expenses
  float average_expenses = get_average_expenses();
  printf("Average expenses: %.2f\n", average_expenses);

  // Get the maximum amount of expenses
  float max_expenses = get_max_expenses();
  printf("Maximum expenses: %.2f\n", max_expenses);

  // Get the minimum amount of expenses
  float min_expenses = get_min_expenses();
  printf("Minimum expenses: %.2f\n", min_expenses);

  return 0;
}