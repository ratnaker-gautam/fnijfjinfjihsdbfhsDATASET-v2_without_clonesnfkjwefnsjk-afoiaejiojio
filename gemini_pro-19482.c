//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_ACCOUNTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_ACCOUNT_NUMBER_LENGTH 20
#define MAX_TRANSACTION_AMOUNT 1000000

// Data types
typedef struct Account {
  char name[MAX_NAME_LENGTH];
  char account_number[MAX_ACCOUNT_NUMBER_LENGTH];
  double balance;
} Account;

typedef struct Transaction {
  char type; // 'D' for deposit, 'W' for withdrawal
  double amount;
  char account_number[MAX_ACCOUNT_NUMBER_LENGTH];
} Transaction;

// Global variables
Account accounts[MAX_ACCOUNTS];
int num_accounts = 0;
Transaction transactions[MAX_ACCOUNTS];
int num_transactions = 0;

// Functions
void create_account(char *name, char *account_number, double balance) {
  if (num_accounts >= MAX_ACCOUNTS) {
    printf("Error: Maximum number of accounts reached.\n");
    return;
  }

  strcpy(accounts[num_accounts].name, name);
  strcpy(accounts[num_accounts].account_number, account_number);
  accounts[num_accounts].balance = balance;
  num_accounts++;
}

void make_deposit(char *account_number, double amount) {
  if (amount <= 0 || amount > MAX_TRANSACTION_AMOUNT) {
    printf("Error: Invalid deposit amount.\n");
    return;
  }

  for (int i = 0; i < num_accounts; i++) {
    if (strcmp(accounts[i].account_number, account_number) == 0) {
      accounts[i].balance += amount;
      Transaction transaction = {'D', amount, account_number};
      transactions[num_transactions++] = transaction;
      printf("Deposit successful.\n");
      return;
    }
  }

  printf("Error: Account not found.\n");
}

void make_withdrawal(char *account_number, double amount) {
  if (amount <= 0 || amount > MAX_TRANSACTION_AMOUNT) {
    printf("Error: Invalid withdrawal amount.\n");
    return;
  }

  for (int i = 0; i < num_accounts; i++) {
    if (strcmp(accounts[i].account_number, account_number) == 0) {
      if (accounts[i].balance >= amount) {
        accounts[i].balance -= amount;
        Transaction transaction = {'W', amount, account_number};
        transactions[num_transactions++] = transaction;
        printf("Withdrawal successful.\n");
        return;
      } else {
        printf("Error: Insufficient funds.\n");
        return;
      }
    }
  }

  printf("Error: Account not found.\n");
}

void print_account_balance(char *account_number) {
  for (int i = 0; i < num_accounts; i++) {
    if (strcmp(accounts[i].account_number, account_number) == 0) {
      printf("Account balance: %.2f\n", accounts[i].balance);
      return;
    }
  }

  printf("Error: Account not found.\n");
}

void print_transaction_history(char *account_number) {
  for (int i = 0; i < num_transactions; i++) {
    if (strcmp(transactions[i].account_number, account_number) == 0) {
      if (transactions[i].type == 'D') {
        printf("Deposit: %.2f\n", transactions[i].amount);
      } else if (transactions[i].type == 'W') {
        printf("Withdrawal: %.2f\n", transactions[i].amount);
      }
    }
  }
}

int main() {
  // Create some sample accounts
  create_account("John Doe", "1234567890", 1000.00);
  create_account("Jane Smith", "9876543210", 2000.00);
  create_account("Michael Jones", "0123456789", 3000.00);

  // Make some sample transactions
  make_deposit("1234567890", 500.00);
  make_withdrawal("9876543210", 300.00);
  make_deposit("0123456789", 1000.00);
  make_withdrawal("1234567890", 700.00);

  // Print the account balances
  printf("Account balances:\n");
  print_account_balance("1234567890");
  print_account_balance("9876543210");
  print_account_balance("0123456789");

  // Print the transaction histories
  printf("Transaction histories:\n");
  print_transaction_history("1234567890");
  print_transaction_history("9876543210");
  print_transaction_history("0123456789");

  return 0;
}