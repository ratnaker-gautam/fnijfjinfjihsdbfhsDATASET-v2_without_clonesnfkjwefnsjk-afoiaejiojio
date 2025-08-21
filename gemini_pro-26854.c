//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: thoughtful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
  int account_number;
  char *first_name;
  char *last_name;
  double balance;
} account;

typedef struct {
  int account_number;
  double amount;
  char *type;
} transaction;

account accounts[MAX_ACCOUNTS];
transaction transactions[MAX_TRANSACTIONS];

int num_accounts = 0;
int num_transactions = 0;

void create_account(int account_number, char *first_name, char *last_name, double balance) {
  accounts[num_accounts].account_number = account_number;
  accounts[num_accounts].first_name = first_name;
  accounts[num_accounts].last_name = last_name;
  accounts[num_accounts].balance = balance;
  num_accounts++;
}

void deposit(int account_number, double amount) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      accounts[i].balance += amount;
      break;
    }
  }
}

void withdraw(int account_number, double amount) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      accounts[i].balance -= amount;
      break;
    }
  }
}

void transfer(int from_account_number, int to_account_number, double amount) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == from_account_number) {
      accounts[i].balance -= amount;
      break;
    }
  }

  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == to_account_number) {
      accounts[i].balance += amount;
      break;
    }
  }
}

void print_account(int account_number) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      printf("Account Number: %d\n", accounts[i].account_number);
      printf("First Name: %s\n", accounts[i].first_name);
      printf("Last Name: %s\n", accounts[i].last_name);
      printf("Balance: %.2f\n", accounts[i].balance);
      break;
    }
  }
}

void print_all_accounts() {
  for (int i = 0; i < num_accounts; i++) {
    printf("Account Number: %d\n", accounts[i].account_number);
    printf("First Name: %s\n", accounts[i].first_name);
    printf("Last Name: %s\n", accounts[i].last_name);
    printf("Balance: %.2f\n\n", accounts[i].balance);
  }
}

int main() {
  // Create some accounts
  create_account(12345, "John", "Doe", 1000.00);
  create_account(67890, "Jane", "Doe", 2000.00);
  create_account(112233, "Bob", "Smith", 3000.00);

  // Deposit money into an account
  deposit(12345, 500.00);

  // Withdraw money from an account
  withdraw(67890, 300.00);

  // Transfer money between accounts
  transfer(112233, 12345, 200.00);

  // Print an account
  print_account(12345);

  // Print all accounts
  print_all_accounts();

  return 0;
}