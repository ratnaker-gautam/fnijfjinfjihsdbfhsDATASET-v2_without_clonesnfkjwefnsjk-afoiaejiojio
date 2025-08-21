//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to store each expense
typedef struct Expense {
  char description[50];
  float amount;
  int date;  // stored as YYYYMMDD
} Expense;

// Array to store all expenses
Expense expenses[100];

// Index of the next available slot in the array
int next_index = 0;

// Function to add a new expense
void add_expense(char *description, float amount, int date) {
  // Check if the array is full
  if (next_index == 100) {
    printf("Error: Expense array is full.\n");
    return;
  }

  // Copy the description, amount, and date into the next available slot in the array
  strcpy(expenses[next_index].description, description);
  expenses[next_index].amount = amount;
  expenses[next_index].date = date;

  // Increment the index of the next available slot
  next_index++;
}

// Function to print all expenses
void print_expenses() {
  // Loop through all expenses in the array
  for (int i = 0; i < next_index; i++) {
    // Print the description, amount, and date of each expense
    printf("%s: $%.2f (%d)\n", expenses[i].description, expenses[i].amount, expenses[i].date);
  }
}

// Function to get the total amount of all expenses
float get_total_amount() {
  // Initialize the total amount to 0
  float total_amount = 0;

  // Loop through all expenses in the array
  for (int i = 0; i < next_index; i++) {
    // Add the amount of each expense to the total amount
    total_amount += expenses[i].amount;
  }

  // Return the total amount
  return total_amount;
}

// Main function
int main() {
  // Add some sample expenses
  add_expense("Groceries", 50.00, 20230101);
  add_expense("Gas", 20.00, 20230105);
  add_expense("Entertainment", 30.00, 20230110);

  // Print all expenses
  print_expenses();

  // Get the total amount of all expenses
  float total_amount = get_total_amount();

  // Print the total amount
  printf("Total amount: $%.2f\n", total_amount);

  return 0;
}