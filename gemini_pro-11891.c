//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of accounts and transactions
#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

// Define the account structure
typedef struct account {
  int account_number;
  char *name;
  double balance;
} account_t;

// Define the transaction structure
typedef struct transaction {
  int account_number;
  char *type;
  double amount;
} transaction_t;

// Create an array of accounts
account_t accounts[MAX_ACCOUNTS];

// Create an array of transactions
transaction_t transactions[MAX_TRANSACTIONS];

// Initialize the number of accounts and transactions
int num_accounts = 0;
int num_transactions = 0;

// Function to create a new account
void create_account(int account_number, char *name, double balance) {
  // Check if the account number is already in use
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      printf("Error: Account number already in use.\n");
      return;
    }
  }

  // Create a new account
  accounts[num_accounts].account_number = account_number;
  accounts[num_accounts].name = strdup(name);
  accounts[num_accounts].balance = balance;

  // Increment the number of accounts
  num_accounts++;
}

// Function to deposit money into an account
void deposit(int account_number, double amount) {
  // Find the account with the given account number
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      // Deposit the money into the account
      accounts[i].balance += amount;

      // Create a transaction record
      transactions[num_transactions].account_number = account_number;
      transactions[num_transactions].type = strdup("deposit");
      transactions[num_transactions].amount = amount;

      // Increment the number of transactions
      num_transactions++;

      return;
    }
  }

  // Print an error message if the account number was not found
  printf("Error: Account number not found.\n");
}

// Function to withdraw money from an account
void withdraw(int account_number, double amount) {
  // Find the account with the given account number
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      // Check if the account has sufficient funds
      if (accounts[i].balance < amount) {
        printf("Error: Insufficient funds.\n");
        return;
      }

      // Withdraw the money from the account
      accounts[i].balance -= amount;

      // Create a transaction record
      transactions[num_transactions].account_number = account_number;
      transactions[num_transactions].type = strdup("withdraw");
      transactions[num_transactions].amount = amount;

      // Increment the number of transactions
      num_transactions++;

      return;
    }
  }

  // Print an error message if the account number was not found
  printf("Error: Account number not found.\n");
}

// Function to transfer money between two accounts
void transfer(int from_account_number, int to_account_number, double amount) {
  // Find the from account
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == from_account_number) {
      // Check if the from account has sufficient funds
      if (accounts[i].balance < amount) {
        printf("Error: Insufficient funds.\n");
        return;
      }

      // Withdraw the money from the from account
      accounts[i].balance -= amount;

      // Find the to account
      for (int j = 0; j < num_accounts; j++) {
        if (accounts[j].account_number == to_account_number) {
          // Deposit the money into the to account
          accounts[j].balance += amount;

          // Create a transaction record
          transactions[num_transactions].account_number = from_account_number;
          transactions[num_transactions].type = strdup("transfer");
          transactions[num_transactions].amount = amount;

          // Increment the number of transactions
          num_transactions++;

          return;
        }
      }

      // Print an error message if the to account number was not found
      printf("Error: To account number not found.\n");
      return;
    }
  }

  // Print an error message if the from account number was not found
  printf("Error: From account number not found.\n");
}

// Function to print the account statements
void print_statements() {
  // Print the account statements for each account
  for (int i = 0; i < num_accounts; i++) {
    printf("Account Number: %d\n", accounts[i].account_number);
    printf("Name: %s\n", accounts[i].name);
    printf("Balance: %.2f\n", accounts[i].balance);
    printf("\n");
  }
}

// Function to print the transaction history
void print_transactions() {
  // Print the transaction history for each transaction
  for (int i = 0; i < num_transactions; i++) {
    printf("Account Number: %d\n", transactions[i].account_number);
    printf("Type: %s\n", transactions[i].type);
    printf("Amount: %.2f\n", transactions[i].amount);
    printf("\n");
  }
}

// Main function
int main() {
  // Create some accounts
  create_account(12345, "John Doe", 1000.00);
  create_account(67890, "Jane Doe", 2000.00);

  // Deposit money into an account
  deposit(12345, 500.00);

  // Withdraw money from an account
  withdraw(67890, 300.00);

  // Transfer money between two accounts
  transfer(12345, 67890, 200.00);

  // Print the account statements
  print_statements();

  // Print the transaction history
  print_transactions();

  return 0;
}