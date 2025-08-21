//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: authentic
// Personal Finance Planner Example Program

#include <stdio.h>
#include <stdlib.h>

// Structure to represent a financial transaction
struct Transaction {
  char type; // 'i' for income, 'e' for expense
  double amount;
  char description[100];
};

// Function to print a transaction
void printTransaction(struct Transaction transaction) {
  printf("%c: $%.2f - %s\n", transaction.type, transaction.amount, transaction.description);
}

// Function to calculate the total income
double calculateIncome(struct Transaction* transactions, int numTransactions) {
  double totalIncome = 0;
  for (int i = 0; i < numTransactions; i++) {
    if (transactions[i].type == 'i') {
      totalIncome += transactions[i].amount;
    }
  }
  return totalIncome;
}

// Function to calculate the total expenses
double calculateExpenses(struct Transaction* transactions, int numTransactions) {
  double totalExpenses = 0;
  for (int i = 0; i < numTransactions; i++) {
    if (transactions[i].type == 'e') {
      totalExpenses += transactions[i].amount;
    }
  }
  return totalExpenses;
}

// Function to calculate the net income
double calculateNetIncome(struct Transaction* transactions, int numTransactions) {
  double totalIncome = calculateIncome(transactions, numTransactions);
  double totalExpenses = calculateExpenses(transactions, numTransactions);
  return totalIncome - totalExpenses;
}

// Function to print the financial summary
void printFinancialSummary(struct Transaction* transactions, int numTransactions) {
  double totalIncome = calculateIncome(transactions, numTransactions);
  double totalExpenses = calculateExpenses(transactions, numTransactions);
  double netIncome = calculateNetIncome(transactions, numTransactions);
  printf("Financial Summary\n");
  printf("Total Income: $%.2f\n", totalIncome);
  printf("Total Expenses: $%.2f\n", totalExpenses);
  printf("Net Income: $%.2f\n", netIncome);
}

// Main function
int main() {
  // Create an array of transactions
  struct Transaction transactions[5] = {
    { 'i', 1000.00, "Salary" },
    { 'i', 2000.00, "Savings" },
    { 'e', 500.00, "Rent" },
    { 'e', 300.00, "Groceries" },
    { 'e', 200.00, "Entertainment" }
  };

  // Print the financial summary
  printFinancialSummary(transactions, 5);

  return 0;
}