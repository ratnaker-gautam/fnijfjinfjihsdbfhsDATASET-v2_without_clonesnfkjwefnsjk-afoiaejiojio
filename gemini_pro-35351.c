//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: ephemeral
#include <stdlib.h>
#include <stdio.h>

struct Account {
  char *name;
  double balance;
};

int main() {
  // Create an array of accounts
  struct Account accounts[] = {
    { "Checking", 1000.0 },
    { "Savings", 2000.0 },
    { "Credit Card", -1000.0 }
  };

  // Compute the total balance
  double total_balance = 0;
  for (int i = 0; i < 3; i++) {
    total_balance += accounts[i].balance;
  }

  // Print the total balance
  printf("Total balance: $%.2f\n", total_balance);

  // Compute the average balance
  double average_balance = total_balance / 3;

  // Print the average balance
  printf("Average balance: $%.2f\n", average_balance);

  // Find the account with the highest balance
  struct Account *highest_balance_account = &accounts[0];
  for (int i = 1; i < 3; i++) {
    if (accounts[i].balance > highest_balance_account->balance) {
      highest_balance_account = &accounts[i];
    }
  }

  // Print the account with the highest balance
  printf("Account with the highest balance: %s\n",
         highest_balance_account->name);

  // Find the account with the lowest balance
  struct Account *lowest_balance_account = &accounts[0];
  for (int i = 1; i < 3; i++) {
    if (accounts[i].balance < lowest_balance_account->balance) {
      lowest_balance_account = &accounts[i];
    }
  }

  // Print the account with the lowest balance
  printf("Account with the lowest balance: %s\n",
         lowest_balance_account->name);

  return 0;
}