//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: genius
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the types of transactions
#define INCOME 1
#define EXPENSE 2

// Define the categories of transactions
#define CATEGORY_FOOD 1
#define CATEGORY_RENT 2
#define CATEGORY_TRANSPORTATION 3
#define CATEGORY_OTHER 4

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the structure of a transaction
typedef struct {
  int type;
  int category;
  float amount;
} transaction;

// Function to add a transaction
void add_transaction(transaction *transactions, int *num_transactions, int type, int category, float amount) {
  if (*num_transactions >= MAX_TRANSACTIONS) {
    printf("Error: Maximum number of transactions reached.\n");
    return;
  }

  transactions[*num_transactions].type = type;
  transactions[*num_transactions].category = category;
  transactions[*num_transactions].amount = amount;
  (*num_transactions)++;
}

// Function to print the transactions
void print_transactions(transaction *transactions, int num_transactions) {
  for (int i = 0; i < num_transactions; i++) {
    printf("Transaction %d:\n", i + 1);
    printf("Type: %s\n", transactions[i].type == INCOME ? "Income" : "Expense");
    printf("Category: %s\n", transactions[i].category == CATEGORY_FOOD ? "Food" : transactions[i].category == CATEGORY_RENT ? "Rent" : transactions[i].category == CATEGORY_TRANSPORTATION ? "Transportation" : "Other");
    printf("Amount: %.2f\n", transactions[i].amount);
    printf("\n");
  }
}

// Function to calculate the total income and expenses
void calculate_totals(transaction *transactions, int num_transactions, float *total_income, float *total_expenses) {
  *total_income = 0;
  *total_expenses = 0;

  for (int i = 0; i < num_transactions; i++) {
    if (transactions[i].type == INCOME) {
      *total_income += transactions[i].amount;
    } else {
      *total_expenses += transactions[i].amount;
    }
  }
}

// Function to print the totals
void print_totals(float total_income, float total_expenses) {
  printf("Total Income: %.2f\n", total_income);
  printf("Total Expenses: %.2f\n", total_expenses);
  printf("\n");
}

// Function to print the menu
void print_menu() {
  printf("Personal Finance Planner\n");
  printf("------------------------\n");
  printf("1. Add a Transaction\n");
  printf("2. Print Transactions\n");
  printf("3. Calculate Totals\n");
  printf("4. Print Totals\n");
  printf("5. Quit\n");
  printf("\n");
}

// Main function
int main() {
  // Declare the array of transactions
  transaction transactions[MAX_TRANSACTIONS];

  // Initialize the number of transactions to 0
  int num_transactions = 0;

  // Initialize the total income and expenses to 0
  float total_income = 0;
  float total_expenses = 0;

  // Print the menu
  print_menu();

  // Get the user's choice
  int choice;
  printf("Enter your choice: ");
  scanf("%d", &choice);

  // While the user does not choose to quit
  while (choice != 5) {
    // Switch on the user's choice
    switch (choice) {
      case 1:  // Add a transaction
        // Get the transaction type
        int type;
        printf("Enter the transaction type (1 for Income, 2 for Expense): ");
        scanf("%d", &type);

        // Get the transaction category
        int category;
        printf("Enter the transaction category (1 for Food, 2 for Rent, 3 for Transportation, 4 for Other): ");
        scanf("%d", &category);

        // Get the transaction amount
        float amount;
        printf("Enter the transaction amount: ");
        scanf("%f", &amount);

        // Add the transaction to the array
        add_transaction(transactions, &num_transactions, type, category, amount);

        break;
      case 2:  // Print transactions
        // Print the transactions
        print_transactions(transactions, num_transactions);

        break;
      case 3:  // Calculate totals
        // Calculate the totals
        calculate_totals(transactions, num_transactions, &total_income, &total_expenses);

        break;
      case 4:  // Print totals
        // Print the totals
        print_totals(total_income, total_expenses);

        break;
      default:
        // Invalid choice
        printf("Error: Invalid choice.\n");
    }

    // Print the menu
    print_menu();

    // Get the user's choice
    printf("Enter your choice: ");
    scanf("%d", &choice);
  }

  return 0;
}