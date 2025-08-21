//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: portable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of accounts
#define MAX_ACCOUNTS 100

// Define the account structure
typedef struct account {
  int account_number;
  char *name;
  double balance;
} account;

// Create an array of accounts
account accounts[MAX_ACCOUNTS];

// Initialize the number of accounts to 0
int num_accounts = 0;

// Function to create a new account
void create_account(int account_number, char *name, double balance) {
  // Check if the array of accounts is full
  if (num_accounts >= MAX_ACCOUNTS) {
    printf("Error: The array of accounts is full.\n");
    return;
  }

  // Find the first empty slot in the array of accounts
  int i;
  for (i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == 0) {
      break;
    }
  }

  // If no empty slot was found, print an error message and return
  if (i == MAX_ACCOUNTS) {
    printf("Error: No empty slot was found in the array of accounts.\n");
    return;
  }

  // Create a new account and store it in the array of accounts
  accounts[i].account_number = account_number;
  accounts[i].name = strdup(name);
  accounts[i].balance = balance;

  // Increment the number of accounts
  num_accounts++;
}

// Function to deposit money into an account
void deposit_money(int account_number, double amount) {
  // Find the account with the specified account number
  int i;
  for (i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == account_number) {
      break;
    }
  }

  // If no account was found, print an error message and return
  if (i == MAX_ACCOUNTS) {
    printf("Error: No account was found with the specified account number.\n");
    return;
  }

  // Deposit the money into the account
  accounts[i].balance += amount;
}

// Function to withdraw money from an account
void withdraw_money(int account_number, double amount) {
  // Find the account with the specified account number
  int i;
  for (i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == account_number) {
      break;
    }
  }

  // If no account was found, print an error message and return
  if (i == MAX_ACCOUNTS) {
    printf("Error: No account was found with the specified account number.\n");
    return;
  }

  // Withdraw the money from the account
  accounts[i].balance -= amount;
}

// Function to print the details of an account
void print_account(int account_number) {
  // Find the account with the specified account number
  int i;
  for (i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == account_number) {
      break;
    }
  }

  // If no account was found, print an error message and return
  if (i == MAX_ACCOUNTS) {
    printf("Error: No account was found with the specified account number.\n");
    return;
  }

  // Print the details of the account
  printf("Account number: %d\n", accounts[i].account_number);
  printf("Name: %s\n", accounts[i].name);
  printf("Balance: %.2f\n", accounts[i].balance);
}

// Function to print the details of all accounts
void print_all_accounts() {
  // Print the details of each account
  int i;
  for (i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number != 0) {
      print_account(accounts[i].account_number);
      printf("\n");
    }
  }
}

// Main function
int main() {
  // Create some accounts
  create_account(12345, "John Doe", 1000.00);
  create_account(54321, "Jane Doe", 2000.00);
  create_account(67890, "John Smith", 3000.00);

  // Deposit money into an account
  deposit_money(12345, 500.00);

  // Withdraw money from an account
  withdraw_money(54321, 100.00);

  // Print the details of an account
  print_account(67890);

  // Print the details of all accounts
  print_all_accounts();

  return 0;
}