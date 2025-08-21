//GEMINI-pro DATASET v1.0 Category: Expense Tracker ; Style: ultraprecise
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CATEGORIES 10
#define MAX_TRANSACTIONS 100

// Define the expense category structure
typedef struct {
  char name[50];
  double allocated_amount;
  double spent_amount;
} Category;

// Define the transaction structure
typedef struct {
  char description[50];
  double amount;
  Category* category;
} Transaction;

// Create an array of expense categories
Category categories[MAX_CATEGORIES];

// Create an array of transactions
Transaction transactions[MAX_TRANSACTIONS];

// Initialize the expense tracker
void init_expense_tracker() {
  // Initialize the expense categories
  for (int i = 0; i < MAX_CATEGORIES; i++) {
    strcpy(categories[i].name, "");
    categories[i].allocated_amount = 0;
    categories[i].spent_amount = 0;
  }

  // Initialize the transactions
  for (int i = 0; i < MAX_TRANSACTIONS; i++) {
    strcpy(transactions[i].description, "");
    transactions[i].amount = 0;
    transactions[i].category = NULL;
  }
}

// Add a new expense category
void add_category(char* name, double allocated_amount) {
  // Find the first empty category slot
  int i;
  for (i = 0; i < MAX_CATEGORIES; i++) {
    if (strcmp(categories[i].name, "") == 0) {
      break;
    }
  }

  // If there are no empty slots, return an error
  if (i == MAX_CATEGORIES) {
    printf("Error: No more categories can be added.\n");
    return;
  }

  // Add the new category to the array
  strcpy(categories[i].name, name);
  categories[i].allocated_amount = allocated_amount;
  categories[i].spent_amount = 0;
}

// Add a new transaction
void add_transaction(char* description, double amount, Category* category) {
  // Find the first empty transaction slot
  int i;
  for (i = 0; i < MAX_TRANSACTIONS; i++) {
    if (strcmp(transactions[i].description, "") == 0) {
      break;
    }
  }

  // If there are no empty slots, return an error
  if (i == MAX_TRANSACTIONS) {
    printf("Error: No more transactions can be added.\n");
    return;
  }

  // Add the new transaction to the array
  strcpy(transactions[i].description, description);
  transactions[i].amount = amount;
  transactions[i].category = category;

  // Update the spent amount for the category
  category->spent_amount += amount;
}

// Get the total spent amount
double get_total_spent_amount() {
  double total_spent_amount = 0;

  // Loop through all the transactions and add up the amounts
  for (int i = 0; i < MAX_TRANSACTIONS; i++) {
    total_spent_amount += transactions[i].amount;
  }

  return total_spent_amount;
}

// Get the total allocated amount
double get_total_allocated_amount() {
  double total_allocated_amount = 0;

  // Loop through all the categories and add up the allocated amounts
  for (int i = 0; i < MAX_CATEGORIES; i++) {
    total_allocated_amount += categories[i].allocated_amount;
  }

  return total_allocated_amount;
}

// Print the expense summary
void print_expense_summary() {
  // Print the header
  printf("Expense Summary\n");
  printf("-------------------------\n");

  // Print the total spent amount
  printf("Total Spent Amount: $%.2f\n", get_total_spent_amount());

  // Print the total allocated amount
  printf("Total Allocated Amount: $%.2f\n", get_total_allocated_amount());

  // Print the categories
  printf("\nCategories:\n");
  for (int i = 0; i < MAX_CATEGORIES; i++) {
    if (strcmp(categories[i].name, "") != 0) {
      printf(" - %s: $%.2f / $%.2f\n", categories[i].name, categories[i].spent_amount, categories[i].allocated_amount);
    }
  }

  // Print the transactions
  printf("\nTransactions:\n");
  for (int i = 0; i < MAX_TRANSACTIONS; i++) {
    if (strcmp(transactions[i].description, "") != 0) {
      printf(" - %s: $%.2f (%s)\n", transactions[i].description, transactions[i].amount, transactions[i].category->name);
    }
  }
}

// Main function
int main() {
  // Initialize the expense tracker
  init_expense_tracker();

  // Add some categories
  add_category("Food", 500);
  add_category("Entertainment", 200);
  add_category("Transportation", 300);

  // Add some transactions
  add_transaction("Dinner at the restaurant", 100, &categories[0]);
  add_transaction("Movie tickets", 50, &categories[1]);
  add_transaction("Gas for the car", 75, &categories[2]);

  // Print the expense summary
  print_expense_summary();

  return 0;
}