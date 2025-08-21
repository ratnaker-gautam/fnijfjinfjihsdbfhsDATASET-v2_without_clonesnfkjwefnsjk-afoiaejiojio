//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: shocked
#include <stdio.h>
#include <stdlib.h>

// Constants for account types
#define SAVINGS 1
#define CURRENT 2

// Constants for transaction types
#define DEPOSIT 1
#define WITHDRAW 2

// Bank account structure
typedef struct {
  int account_number;
  int account_type;
  double balance;
} bank_account;

// Initialize a bank account
void initialize_account(bank_account *account, int account_number, int account_type, double balance) {
  account->account_number = account_number;
  account->account_type = account_type;
  account->balance = balance;
}

// Deposit money into an account
void deposit(bank_account *account, double amount) {
  account->balance += amount;
}

// Withdraw money from an account
void withdraw(bank_account *account, double amount) {
  if (amount <= account->balance) {
    account->balance -= amount;
  } else {
    printf("Insufficient funds\n");
  }
}

// Print account details
void print_account(bank_account *account) {
  printf("Account Number: %d\n", account->account_number);
  printf("Account Type: %s\n", account->account_type == SAVINGS ? "Savings" : "Current");
  printf("Balance: %f\n", account->balance);
}

// Main function
int main() {
  // Create a new bank account
  bank_account account;
  initialize_account(&account, 123456789, SAVINGS, 1000.0);

  // Make a deposit
  deposit(&account, 500.0);

  // Withdraw money
  withdraw(&account, 300.0);

  // Print account details
  print_account(&account);

  return 0;
}