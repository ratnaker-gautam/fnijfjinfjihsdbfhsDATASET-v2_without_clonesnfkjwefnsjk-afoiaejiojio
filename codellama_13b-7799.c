//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: lively
/*
 * A unique C Banking Record System example program in a lively style
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

// Structure for bank account
typedef struct {
  char name[50];
  char account_number[20];
  float balance;
} Account;

// Structure for bank transaction
typedef struct {
  char account_number[20];
  float amount;
  char transaction_type[20];
  time_t timestamp;
} Transaction;

// Function to add a new account
void addAccount(Account* accounts, int* num_accounts, char* name, char* account_number, float balance) {
  // Check if account number already exists
  for (int i = 0; i < *num_accounts; i++) {
    if (strcmp(accounts[i].account_number, account_number) == 0) {
      printf("Account number already exists.\n");
      return;
    }
  }

  // Add new account to the list
  Account account;
  strcpy(account.name, name);
  strcpy(account.account_number, account_number);
  account.balance = balance;
  accounts[*num_accounts] = account;
  *num_accounts += 1;
  printf("Account added successfully.\n");
}

// Function to deposit money into an account
void deposit(Account* accounts, int num_accounts, char* account_number, float amount) {
  // Check if account number exists
  for (int i = 0; i < num_accounts; i++) {
    if (strcmp(accounts[i].account_number, account_number) == 0) {
      // Add amount to balance
      accounts[i].balance += amount;
      printf("Deposit successful.\n");
      return;
    }
  }
  printf("Account number not found.\n");
}

// Function to withdraw money from an account
void withdraw(Account* accounts, int num_accounts, char* account_number, float amount) {
  // Check if account number exists
  for (int i = 0; i < num_accounts; i++) {
    if (strcmp(accounts[i].account_number, account_number) == 0) {
      // Check if balance is sufficient
      if (accounts[i].balance >= amount) {
        // Subtract amount from balance
        accounts[i].balance -= amount;
        printf("Withdrawal successful.\n");
        return;
      }
      printf("Insufficient balance.\n");
      return;
    }
  }
  printf("Account number not found.\n");
}

// Function to print all accounts
void printAccounts(Account* accounts, int num_accounts) {
  printf("Accounts:\n");
  for (int i = 0; i < num_accounts; i++) {
    printf("%s - %s - %f\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
  }
}

// Function to print transactions
void printTransactions(Transaction* transactions, int num_transactions) {
  printf("Transactions:\n");
  for (int i = 0; i < num_transactions; i++) {
    printf("%s - %f - %s - %s\n", transactions[i].account_number, transactions[i].amount, transactions[i].transaction_type, asctime(gmtime(&transactions[i].timestamp)));
  }
}

int main() {
  // Initialize accounts and transactions
  Account accounts[10];
  int num_accounts = 0;
  Transaction transactions[10];
  int num_transactions = 0;

  // Add accounts
  addAccount(accounts, &num_accounts, "John Doe", "1234567890", 1000.00);
  addAccount(accounts, &num_accounts, "Jane Doe", "9876543210", 2000.00);

  // Perform transactions
  deposit(accounts, num_accounts, "1234567890", 500.00);
  withdraw(accounts, num_accounts, "1234567890", 200.00);
  deposit(accounts, num_accounts, "9876543210", 1000.00);
  withdraw(accounts, num_accounts, "9876543210", 500.00);

  // Print accounts and transactions
  printAccounts(accounts, num_accounts);
  printTransactions(transactions, num_transactions);

  return 0;
}