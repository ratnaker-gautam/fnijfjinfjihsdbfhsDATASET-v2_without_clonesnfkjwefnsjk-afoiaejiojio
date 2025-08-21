//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: complex
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of categories and transactions
#define MAX_CATEGORIES  100
#define MAX_TRANSACTIONS 1000

// Define the structure of a category
typedef struct {
  char name[50];
  double budget;
  double actual;
} Category;

// Define the structure of a transaction
typedef struct {
  char date[11];
  char description[100];
  double amount;
  char category[50];
} Transaction;

// Define the global variables
Category categories[MAX_CATEGORIES];
Transaction transactions[MAX_TRANSACTIONS];
int numCategories = 0;
int numTransactions = 0;

// Function to add a category
void addCategory(char *name, double budget) {
  // Check if the category already exists
  for (int i = 0; i < numCategories; i++) {
    if (strcmp(categories[i].name, name) == 0) {
      printf("Category '%s' already exists.\n", name);
      return;
    }
  }

  // Add the new category
  strcpy(categories[numCategories].name, name);
  categories[numCategories].budget = budget;
  categories[numCategories].actual = 0.0;
  numCategories++;
}

// Function to add a transaction
void addTransaction(char *date, char *description, double amount, char* category) {
  // Check if the category exists
  int categoryIndex = -1;
  for (int i = 0; i < numCategories; i++) {
    if (strcmp(categories[i].name, category) == 0) {
      categoryIndex = i;
      break;
    }
  }

  // If the category does not exist, add it
  if (categoryIndex == -1) {
    addCategory(category, 0.0);
    categoryIndex = numCategories - 1;
  }

  // Add the new transaction
  strcpy(transactions[numTransactions].date, date);
  strcpy(transactions[numTransactions].description, description);
  transactions[numTransactions].amount = amount;
  strcpy(transactions[numTransactions].category, category);
  numTransactions++;

  // Update the actual spending for the category
  categories[categoryIndex].actual += amount;
}

// Function to print the budget report
void printBudgetReport() {
  printf("Budget Report\n");
  printf("---------------------\n");
  printf("%-20s%-10s%-10s%-10s\n", "Category", "Budget", "Actual", "Remaining");
  for (int i = 0; i < numCategories; i++) {
    printf("%-20s$%-10.2f$%-10.2f$%-10.2f\n", categories[i].name, categories[i].budget, categories[i].actual, categories[i].budget - categories[i].actual);
  }
}

// Function to print the transaction history
void printTransactionHistory() {
  printf("Transaction History\n");
  printf("---------------------\n");
  printf("%-10s%-20s%-10s%-50s\n", "Date", "Category", "Amount", "Description");
  for (int i = 0; i < numTransactions; i++) {
    printf("%-10s%-20s$%-10.2f%-50s\n", transactions[i].date, transactions[i].category, transactions[i].amount, transactions[i].description);
  }
}

// Main function
int main() {
  // Add some sample categories
  addCategory("Groceries", 200.0);
  addCategory("Entertainment", 100.0);
  addCategory("Transportation", 300.0);

  // Add some sample transactions
  addTransaction("2023-01-01", "Groceries", 50.0, "Food for the week");
  addTransaction("2023-01-05", "Entertainment", 30.0, "Movie tickets");
  addTransaction("2023-01-10", "Transportation", 40.0, "Gas for the car");
  addTransaction("2023-01-15", "Groceries", 60.0, "Groceries for the week");
  addTransaction("2023-01-20", "Entertainment", 20.0, "Dinner at a restaurant");
  addTransaction("2023-01-25", "Transportation", 50.0, "Car maintenance");

  // Print the budget report
  printBudgetReport();

  // Print the transaction history
  printTransactionHistory();

  return 0;
}