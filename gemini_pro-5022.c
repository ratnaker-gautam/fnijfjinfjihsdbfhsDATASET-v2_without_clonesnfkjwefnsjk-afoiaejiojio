//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of accounts and transactions
#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

// Define the account structure
typedef struct {
  int account_number;
  char name[50];
  double balance;
  int num_transactions;
  int transactions[MAX_TRANSACTIONS];
} account_t;

// Define the transaction structure
typedef struct {
  int transaction_id;
  int account_number;
  char type;
  double amount;
} transaction_t;

// Define the bank structure
typedef struct {
  int num_accounts;
  account_t accounts[MAX_ACCOUNTS];
  int num_transactions;
  transaction_t transactions[MAX_TRANSACTIONS];
} bank_t;

// Function to create a new account
void create_account(bank_t *bank, int account_number, char *name, double balance) {
  // Check if the account number is already in use
  for (int i = 0; i < bank->num_accounts; i++) {
    if (bank->accounts[i].account_number == account_number) {
      printf("Account number %d is already in use.\n", account_number);
      return;
    }
  }

  // Create the new account
  account_t account;
  account.account_number = account_number;
  strcpy(account.name, name);
  account.balance = balance;
  account.num_transactions = 0;

  // Add the new account to the bank
  bank->accounts[bank->num_accounts] = account;
  bank->num_accounts++;
}

// Function to deposit money into an account
void deposit(bank_t *bank, int account_number, double amount) {
  // Find the account
  int index = -1;
  for (int i = 0; i < bank->num_accounts; i++) {
    if (bank->accounts[i].account_number == account_number) {
      index = i;
      break;
    }
  }

  // Check if the account was found
  if (index == -1) {
    printf("Account number %d not found.\n", account_number);
    return;
  }

  // Deposit the money
  bank->accounts[index].balance += amount;

  // Create a transaction record
  transaction_t transaction;
  transaction.transaction_id = bank->num_transactions;
  transaction.account_number = account_number;
  transaction.type = 'D';
  transaction.amount = amount;

  // Add the transaction to the bank
  bank->transactions[bank->num_transactions] = transaction;
  bank->num_transactions++;
}

// Function to withdraw money from an account
void withdraw(bank_t *bank, int account_number, double amount) {
  // Find the account
  int index = -1;
  for (int i = 0; i < bank->num_accounts; i++) {
    if (bank->accounts[i].account_number == account_number) {
      index = i;
      break;
    }
  }

  // Check if the account was found
  if (index == -1) {
    printf("Account number %d not found.\n", account_number);
    return;
  }

  // Withdraw the money
  if (bank->accounts[index].balance < amount) {
    printf("Insufficient funds.\n");
    return;
  }
  bank->accounts[index].balance -= amount;

  // Create a transaction record
  transaction_t transaction;
  transaction.transaction_id = bank->num_transactions;
  transaction.account_number = account_number;
  transaction.type = 'W';
  transaction.amount = amount;

  // Add the transaction to the bank
  bank->transactions[bank->num_transactions] = transaction;
  bank->num_transactions++;
}

// Function to transfer money between accounts
void transfer(bank_t *bank, int from_account_number, int to_account_number, double amount) {
  // Find the from account
  int from_index = -1;
  for (int i = 0; i < bank->num_accounts; i++) {
    if (bank->accounts[i].account_number == from_account_number) {
      from_index = i;
      break;
    }
  }

  // Check if the from account was found
  if (from_index == -1) {
    printf("From account number %d not found.\n", from_account_number);
    return;
  }

  // Find the to account
  int to_index = -1;
  for (int i = 0; i < bank->num_accounts; i++) {
    if (bank->accounts[i].account_number == to_account_number) {
      to_index = i;
      break;
    }
  }

  // Check if the to account was found
  if (to_index == -1) {
    printf("To account number %d not found.\n", to_account_number);
    return;
  }

  // Transfer the money
  if (bank->accounts[from_index].balance < amount) {
    printf("Insufficient funds.\n");
    return;
  }
  bank->accounts[from_index].balance -= amount;
  bank->accounts[to_index].balance += amount;

  // Create a transaction record
  transaction_t transaction;
  transaction.transaction_id = bank->num_transactions;
  transaction.account_number = from_account_number;
  transaction.type = 'T';
  transaction.amount = amount;

  // Add the transaction to the bank
  bank->transactions[bank->num_transactions] = transaction;
  bank->num_transactions++;
}

// Function to print the account statement
void print_statement(bank_t *bank, int account_number) {
  // Find the account
  int index = -1;
  for (int i = 0; i < bank->num_accounts; i++) {
    if (bank->accounts[i].account_number == account_number) {
      index = i;
      break;
    }
  }

  // Check if the account was found
  if (index == -1) {
    printf("Account number %d not found.\n", account_number);
    return;
  }

  // Print the account statement
  printf("Account Number: %d\n", bank->accounts[index].account_number);
  printf("Name: %s\n", bank->accounts[index].name);
  printf("Balance: %.2f\n", bank->accounts[index].balance);
  printf("Transactions:\n");
  for (int i = 0; i < bank->accounts[index].num_transactions; i++) {
    transaction_t transaction = bank->transactions[bank->accounts[index].transactions[i]];
    printf("  %c %.2f\n", transaction.type, transaction.amount);
  }
}

// Function to main menu

int main() {
  // Create a new bank
  bank_t bank;
  bank.num_accounts = 0;
  bank.num_transactions = 0;

  // Create some sample accounts
  create_account(&bank, 12345, "John Smith", 1000.00);
  create_account(&bank, 54321, "Jane Doe", 2000.00);

  // Deposit some money into the accounts
  deposit(&bank, 12345, 500.00);
  deposit(&bank, 54321, 300.00);

  // Withdraw some money from the accounts
  withdraw(&bank, 12345, 200.00);
  withdraw(&bank, 54321, 100.00);

  // Transfer some money between the accounts
  transfer(&bank, 12345, 54321, 100.00);

  // Print the account statements
  print_statement(&bank, 12345);
  print_statement(&bank, 54321);

  return 0;
}