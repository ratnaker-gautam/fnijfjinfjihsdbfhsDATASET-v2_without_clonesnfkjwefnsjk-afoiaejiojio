//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: unmistakable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char *name;
  double balance;
} account_t;

typedef struct {
  char *name;
  double income;
  double expenses;
} budget_t;

int main() {
  // Create an array of accounts
  account_t accounts[] = {
    {"Checking", 1000.00},
    {"Savings", 2000.00},
    {"Credit Card", -500.00}
  };

  // Create an array of budgets
  budget_t budgets[] = {
    {"January", 2500.00, 2000.00},
    {"February", 2600.00, 2100.00},
    {"March", 2700.00, 2200.00}
  };

  // Get the user's input
  char input[100];
  printf("What would you like to do?\n");
  printf("1. View accounts\n");
  printf("2. View budgets\n");
  printf("3. Add a transaction\n");
  printf("4. Quit\n");
  scanf("%s", input);

  // Parse the user's input
  int choice = atoi(input);

  // Perform the user's requested action
  switch (choice) {
    case 1:
      // View accounts
      for (int i = 0; i < sizeof(accounts) / sizeof(account_t); i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
      }
      break;

    case 2:
      // View budgets
      for (int i = 0; i < sizeof(budgets) / sizeof(budget_t); i++) {
        printf("%s: $%.2f (income), $%.2f (expenses)\n", budgets[i].name, budgets[i].income, budgets[i].expenses);
      }
      break;

    case 3:
      // Add a transaction
      char transaction_type[100];
      double amount;
      printf("What type of transaction would you like to add?\n");
      printf("1. Income\n");
      printf("2. Expense\n");
      scanf("%s", transaction_type);

      printf("What is the amount of the transaction?\n");
      scanf("%lf", &amount);

      // Get the account for the transaction
      char account_name[100];
      printf("What account is the transaction for?\n");
      scanf("%s", account_name);

      // Find the account by name
      account_t *account = NULL;
      for (int i = 0; i < sizeof(accounts) / sizeof(account_t); i++) {
        if (strcmp(accounts[i].name, account_name) == 0) {
          account = &accounts[i];
          break;
        }
      }

      // If the account was not found, create a new one
      if (account == NULL) {
        account = malloc(sizeof(account_t));
        account->name = strdup(account_name);
        account->balance = 0.00;

        // Add the account to the array of accounts
        accounts[sizeof(
          accounts) / sizeof(account_t) - 1] = *account;
      }

      // Add the transaction to the account
      if (strcmp(transaction_type, "Income") == 0) {
        account->balance += amount;
      } else if (strcmp(transaction_type, "Expense") == 0) {
        account->balance -= amount;
      }

      break;

    case 4:
      // Quit
      printf("Goodbye!\n");
      break;
  }

  return 0;
}