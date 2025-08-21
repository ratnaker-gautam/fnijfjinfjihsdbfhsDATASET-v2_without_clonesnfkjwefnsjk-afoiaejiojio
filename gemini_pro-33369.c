//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of accounts
#define MAX_ACCOUNTS 100

// Define the account structure
typedef struct {
  int account_number;
  char *name;
  double balance;
} account_t;

// Create an array of accounts
account_t accounts[MAX_ACCOUNTS];

// Create a new account
void create_account(int account_number, char *name, double balance) {
  // Check if the account number is already in use
  for (int i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == account_number) {
      printf("Error: Account number already in use.\n");
      return;
    }
  }

  // Find the first empty slot in the array
  int index = -1;
  for (int i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == 0) {
      index = i;
      break;
    }
  }

  // If there are no empty slots, print an error message
  if (index == -1) {
    printf("Error: No more accounts can be created.\n");
    return;
  }

  // Create the new account
  accounts[index].account_number = account_number;
  accounts[index].name = strdup(name);
  accounts[index].balance = balance;

  // Print a success message
  printf("Account created successfully.\n");
}

// Deposit money into an account
void deposit_money(int account_number, double amount) {
  // Check if the account number is valid
  int index = -1;
  for (int i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == account_number) {
      index = i;
      break;
    }
  }

  // If the account number is invalid, print an error message
  if (index == -1) {
    printf("Error: Invalid account number.\n");
    return;
  }

  // Deposit the money into the account
  accounts[index].balance += amount;

  // Print a success message
  printf("Money deposited successfully.\n");
}

// Withdraw money from an account
void withdraw_money(int account_number, double amount) {
  // Check if the account number is valid
  int index = -1;
  for (int i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == account_number) {
      index = i;
      break;
    }
  }

  // If the account number is invalid, print an error message
  if (index == -1) {
    printf("Error: Invalid account number.\n");
    return;
  }

  // Check if the amount to be withdrawn is greater than the account balance
  if (amount > accounts[index].balance) {
    printf("Error: Insufficient funds.\n");
    return;
  }

  // Withdraw the money from the account
  accounts[index].balance -= amount;

  // Print a success message
  printf("Money withdrawn successfully.\n");
}

// Transfer money between two accounts
void transfer_money(int from_account_number, int to_account_number, double amount) {
  // Check if the from account number is valid
  int from_index = -1;
  for (int i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == from_account_number) {
      from_index = i;
      break;
    }
  }

  // If the from account number is invalid, print an error message
  if (from_index == -1) {
    printf("Error: Invalid from account number.\n");
    return;
  }

  // Check if the to account number is valid
  int to_index = -1;
  for (int i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == to_account_number) {
      to_index = i;
      break;
    }
  }

  // If the to account number is invalid, print an error message
  if (to_index == -1) {
    printf("Error: Invalid to account number.\n");
    return;
  }

  // Check if the amount to be transferred is greater than the from account balance
  if (amount > accounts[from_index].balance) {
    printf("Error: Insufficient funds.\n");
    return;
  }

  // Transfer the money
  accounts[from_index].balance -= amount;
  accounts[to_index].balance += amount;

  // Print a success message
  printf("Money transferred successfully.\n");
}

// Print the account details
void print_account_details(int account_number) {
  // Check if the account number is valid
  int index = -1;
  for (int i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].account_number == account_number) {
      index = i;
      break;
    }
  }

  // If the account number is invalid, print an error message
  if (index == -1) {
    printf("Error: Invalid account number.\n");
    return;
  }

  // Print the account details
  printf("Account Number: %d\n", accounts[index].account_number);
  printf("Name: %s\n", accounts[index].name);
  printf("Balance: %.2f\n", accounts[index].balance);
}

// Main function
int main() {
  // Create some accounts
  create_account(123456, "John Doe", 1000.00);
  create_account(654321, "Jane Doe", 500.00);

  // Deposit money into an account
  deposit_money(123456, 200.00);

  // Withdraw money from an account
  withdraw_money(654321, 100.00);

  // Transfer money between two accounts
  transfer_money(123456, 654321, 50.00);

  // Print the account details
  print_account_details(123456);
  print_account_details(654321);

  return 0;
}