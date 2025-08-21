//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of expenses that can be tracked
#define MAX_EXPENSES 50

// Define the structure of an expense
typedef struct Expense {
  char description[50];
  float amount;
  char date[11];
} Expense;

// Function to add an expense to the list
void addExpense(Expense expenses[], int *numExpenses, char *description, float amount, char *date) {
  // Check if the maximum number of expenses has been reached
  if (*numExpenses >= MAX_EXPENSES) {
    printf("Error: Maximum number of expenses reached.\n");
    return;
  }

  // Get the index of the next available slot
  int index = *numExpenses;

  // Copy the expense data into the list
  strcpy(expenses[index].description, description);
  expenses[index].amount = amount;
  strcpy(expenses[index].date, date);

  // Increment the number of expenses
  (*numExpenses)++;
}

// Function to print the list of expenses
void printExpenses(Expense expenses[], int numExpenses) {
  // Print the header
  printf("%-5s %-20s %-10s %-10s\n", "ID", "Description", "Amount", "Date");

  // Print each expense
  for (int i = 0; i < numExpenses; i++) {
    printf("%-5d %-20s %-10.2f %-10s\n", i + 1, expenses[i].description, expenses[i].amount, expenses[i].date);
  }
}

// Function to sort the list of expenses by amount
void sortExpenses(Expense expenses[], int numExpenses) {
  // Use the bubble sort algorithm to sort the expenses
  for (int i = 0; i < numExpenses; i++) {
    for (int j = 0; j < numExpenses - i - 1; j++) {
      if (expenses[j].amount > expenses[j + 1].amount) {
        // Swap the expenses
        Expense temp = expenses[j];
        expenses[j] = expenses[j + 1];
        expenses[j + 1] = temp;
      }
    }
  }
}

// Function to get the total amount of expenses
float getTotalAmount(Expense expenses[], int numExpenses) {
  // Initialize the total amount to 0
  float totalAmount = 0;

  // Add up the amount of each expense
  for (int i = 0; i < numExpenses; i++) {
    totalAmount += expenses[i].amount;
  }

  // Return the total amount
  return totalAmount;
}

// Function to get the average amount of expenses
float getAverageAmount(Expense expenses[], int numExpenses) {
  // Get the total amount of expenses
  float totalAmount = getTotalAmount(expenses, numExpenses);

  // Calculate the average amount
  float averageAmount = totalAmount / numExpenses;

  // Return the average amount
  return averageAmount;
}

// Function to get the maximum amount of expenses
float getMaximumAmount(Expense expenses[], int numExpenses) {
  // Initialize the maximum amount to 0
  float maximumAmount = 0;

  // Find the maximum amount
  for (int i = 0; i < numExpenses; i++) {
    if (expenses[i].amount > maximumAmount) {
      maximumAmount = expenses[i].amount;
    }
  }

  // Return the maximum amount
  return maximumAmount;
}

// Function to get the minimum amount of expenses
float getMinimumAmount(Expense expenses[], int numExpenses) {
  // Initialize the minimum amount to 0
  float minimumAmount = 0;

  // Find the minimum amount
  for (int i = 0; i < numExpenses; i++) {
    if (expenses[i].amount < minimumAmount) {
      minimumAmount = expenses[i].amount;
    }
  }

  // Return the minimum amount
  return minimumAmount;
}

// Main function
int main() {
  // Declare the array of expenses
  Expense expenses[MAX_EXPENSES];

  // Initialize the number of expenses to 0
  int numExpenses = 0;

  // Add some sample expenses to the list
  addExpense(expenses, &numExpenses, "Groceries", 100.00, "2023-03-08");
  addExpense(expenses, &numExpenses, "Gas", 50.00, "2023-03-10");
  addExpense(expenses, &numExpenses, "Entertainment", 25.00, "2023-03-12");
  addExpense(expenses, &numExpenses, "Rent", 1200.00, "2023-03-15");
  addExpense(expenses, &numExpenses, "Utilities", 150.00, "2023-03-20");

  // Print the list of expenses
  printExpenses(expenses, numExpenses);

  // Sort the list of expenses by amount
  sortExpenses(expenses, numExpenses);

  // Print the sorted list of expenses
  printExpenses(expenses, numExpenses);

  // Get the total amount of expenses
  float totalAmount = getTotalAmount(expenses, numExpenses);

  // Get the average amount of expenses
  float averageAmount = getAverageAmount(expenses, numExpenses);

  // Get the maximum amount of expenses
  float maximumAmount = getMaximumAmount(expenses, numExpenses);

  // Get the minimum amount of expenses
  float minimumAmount = getMinimumAmount(expenses, numExpenses);

  // Print the total, average, maximum, and minimum amounts
  printf("Total amount: %.2f\n", totalAmount);
  printf("Average amount: %.2f\n", averageAmount);
  printf("Maximum amount: %.2f\n", maximumAmount);
  printf("Minimum amount: %.2f\n", minimumAmount);

  return 0;
}