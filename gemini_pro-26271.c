//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: future-proof
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the maximum length of a transaction description
#define MAX_DESCRIPTION_LENGTH 50

// Define the maximum number of categories
#define MAX_CATEGORIES 10

// Define the maximum length of a category name
#define MAX_CATEGORY_LENGTH 20

// Define the transaction types
typedef enum {
  INCOME,
  EXPENSE
} transaction_type;

// Define the transaction struct
typedef struct {
  transaction_type type;
  double amount;
  char description[MAX_DESCRIPTION_LENGTH];
  char category[MAX_CATEGORY_LENGTH];
  time_t date;
} transaction;

// Define the personal finance planner struct
typedef struct {
  transaction transactions[MAX_TRANSACTIONS];
  int num_transactions;
  char categories[MAX_CATEGORIES][MAX_CATEGORY_LENGTH];
  int num_categories;
} personal_finance_planner;

// Create a new personal finance planner
personal_finance_planner* create_personal_finance_planner() {
  personal_finance_planner* planner = malloc(sizeof(personal_finance_planner));
  planner->num_transactions = 0;
  planner->num_categories = 0;
  return planner;
}

// Destroy a personal finance planner
void destroy_personal_finance_planner(personal_finance_planner* planner) {
  free(planner);
}

// Add a transaction to a personal finance planner
void add_transaction(personal_finance_planner* planner, transaction* transaction) {
  if (planner->num_transactions < MAX_TRANSACTIONS) {
    planner->transactions[planner->num_transactions++] = *transaction;
  }
}

// Add a category to a personal finance planner
void add_category(personal_finance_planner* planner, char* category) {
  if (planner->num_categories < MAX_CATEGORIES) {
    strcpy(planner->categories[planner->num_categories++], category);
  }
}

// Print the transactions in a personal finance planner
void print_transactions(personal_finance_planner* planner) {
  printf("Transactions:\n");
  for (int i = 0; i < planner->num_transactions; i++) {
    transaction* transaction = &planner->transactions[i];
    printf("  - %s %s %f (%s)\n",
      transaction->type == INCOME ? "Income" : "Expense",
      transaction->description,
      transaction->amount,
      transaction->category);
  }
}

// Print the categories in a personal finance planner
void print_categories(personal_finance_planner* planner) {
  printf("Categories:\n");
  for (int i = 0; i < planner->num_categories; i++) {
    printf("  - %s\n", planner->categories[i]);
  }
}

// Get the total income in a personal finance planner
double get_total_income(personal_finance_planner* planner) {
  double total_income = 0;
  for (int i = 0; i < planner->num_transactions; i++) {
    transaction* transaction = &planner->transactions[i];
    if (transaction->type == INCOME) {
      total_income += transaction->amount;
    }
  }
  return total_income;
}

// Get the total expenses in a personal finance planner
double get_total_expenses(personal_finance_planner* planner) {
  double total_expenses = 0;
  for (int i = 0; i < planner->num_transactions; i++) {
    transaction* transaction = &planner->transactions[i];
    if (transaction->type == EXPENSE) {
      total_expenses += transaction->amount;
    }
  }
  return total_expenses;
}

// Get the net income in a personal finance planner
double get_net_income(personal_finance_planner* planner) {
  return get_total_income(planner) - get_total_expenses(planner);
}

// Main function
int main() {
  // Create a new personal finance planner
  personal_finance_planner* planner = create_personal_finance_planner();

  // Add some transactions to the planner
  transaction transaction1 = {
    .type = INCOME,
    .amount = 1000,
    .description = "Salary",
    .category = "Income"
  };
  add_transaction(planner, &transaction1);

  transaction transaction2 = {
    .type = EXPENSE,
    .amount = 200,
    .description = "Rent",
    .category = "Housing"
  };
  add_transaction(planner, &transaction2);

  transaction transaction3 = {
    .type = EXPENSE,
    .amount = 100,
    .description = "Groceries",
    .category = "Food"
  };
  add_transaction(planner, &transaction3);

  // Add some categories to the planner
  add_category(planner, "Income");
  add_category(planner, "Housing");
  add_category(planner, "Food");

  // Print the transactions and categories in the planner
  print_transactions(planner);
  print_categories(planner);

  // Get the total income, expenses, and net income in the planner
  double total_income = get_total_income(planner);
  double total_expenses = get_total_expenses(planner);
  double net_income = get_net_income(planner);

  // Print the total income, expenses, and net income
  printf("Total Income: %f\n", total_income);
  printf("Total Expenses: %f\n", total_expenses);
  printf("Net Income: %f\n", net_income);

  // Destroy the personal finance planner
  destroy_personal_finance_planner(planner);

  return 0;
}