//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: protected
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100

// Account struct
typedef struct Account {
  int account_number;
  char *name;
  double balance;
} Account;

// Account array
Account accounts[MAX_ACCOUNTS];

// Initialize the accounts array
void init_accounts() {
  for (int i = 0; i < MAX_ACCOUNTS; i++) {
    accounts[i].account_number = 0;
    accounts[i].name = NULL;
    accounts[i].balance = 0.0;
  }
}

// Create a new account
void create_account(int account_number, char *name, double balance) {
  // Check if the account number is valid
  if (account_number < 0 || account_number >= MAX_ACCOUNTS) {
    printf("Invalid account number\n");
    return;
  }

  // Check if the account already exists
  if (accounts[account_number].account_number != 0) {
    printf("Account already exists\n");
    return;
  }

  // Create the new account
  accounts[account_number].account_number = account_number;
  accounts[account_number].name = strdup(name);
  accounts[account_number].balance = balance;

  printf("Account created successfully\n");
}

// Deposit money into an account
void deposit_money(int account_number, double amount) {
  // Check if the account number is valid
  if (account_number < 0 || account_number >= MAX_ACCOUNTS) {
    printf("Invalid account number\n");
    return;
  }

  // Check if the account exists
  if (accounts[account_number].account_number == 0) {
    printf("Account does not exist\n");
    return;
  }

  // Deposit the money
  accounts[account_number].balance += amount;

  printf("Money deposited successfully\n");
}

// Withdraw money from an account
void withdraw_money(int account_number, double amount) {
  // Check if the account number is valid
  if (account_number < 0 || account_number >= MAX_ACCOUNTS) {
    printf("Invalid account number\n");
    return;
  }

  // Check if the account exists
  if (accounts[account_number].account_number == 0) {
    printf("Account does not exist\n");
    return;
  }

  // Check if the account has enough money
  if (accounts[account_number].balance < amount) {
    printf("Insufficient funds\n");
    return;
  }

  // Withdraw the money
  accounts[account_number].balance -= amount;

  printf("Money withdrawn successfully\n");
}

// Transfer money between accounts
void transfer_money(int from_account_number, int to_account_number, double amount) {
  // Check if the from account number is valid
  if (from_account_number < 0 || from_account_number >= MAX_ACCOUNTS) {
    printf("Invalid from account number\n");
    return;
  }

  // Check if the to account number is valid
  if (to_account_number < 0 || to_account_number >= MAX_ACCOUNTS) {
    printf("Invalid to account number\n");
    return;
  }

  // Check if the from account exists
  if (accounts[from_account_number].account_number == 0) {
    printf("From account does not exist\n");
    return;
  }

  // Check if the to account exists
  if (accounts[to_account_number].account_number == 0) {
    printf("To account does not exist\n");
    return;
  }

  // Check if the from account has enough money
  if (accounts[from_account_number].balance < amount) {
    printf("Insufficient funds\n");
    return;
  }

  // Transfer the money
  accounts[from_account_number].balance -= amount;
  accounts[to_account_number].balance += amount;

  printf("Money transferred successfully\n");
}

// Print the account information
void print_account(int account_number) {
  // Check if the account number is valid
  if (account_number < 0 || account_number >= MAX_ACCOUNTS) {
    printf("Invalid account number\n");
    return;
  }

  // Check if the account exists
  if (accounts[account_number].account_number == 0) {
    printf("Account does not exist\n");
    return;
  }

  // Print the account information
  printf("Account number: %d\n", accounts[account_number].account_number);
  printf("Name: %s\n", accounts[account_number].name);
  printf("Balance: %f\n", accounts[account_number].balance);
}

// Main function
int main() {
  // Initialize the accounts array
  init_accounts();

  // Create some accounts
  create_account(12345, "John Doe", 1000.0);
  create_account(67890, "Jane Doe", 2000.0);

  // Deposit money into an account
  deposit_money(12345, 500.0);

  // Withdraw money from an account
  withdraw_money(67890, 300.0);

  // Transfer money between accounts
  transfer_money(12345, 67890, 200.0);

  // Print the account information
  print_account(12345);
  print_account(67890);

  return 0;
}