//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: scientific
// A C Banking Record System Example Program

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100

typedef struct {
  int account_number;
  char name[50];
  double balance;
} account_t;

account_t accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void create_account(int account_number, char *name, double balance) {
  if (num_accounts >= MAX_ACCOUNTS) {
    printf("Error: maximum number of accounts reached.\n");
    return;
  }

  accounts[num_accounts].account_number = account_number;
  strcpy(accounts[num_accounts].name, name);
  accounts[num_accounts].balance = balance;

  num_accounts++;
}

void deposit(int account_number, double amount) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      accounts[i].balance += amount;
      printf("Deposit successful.\n");
      return;
    }
  }

  printf("Error: account not found.\n");
}

void withdraw(int account_number, double amount) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      if (accounts[i].balance >= amount) {
        accounts[i].balance -= amount;
        printf("Withdrawal successful.\n");
        return;
      } else {
        printf("Error: insufficient funds.\n");
        return;
      }
    }
  }

  printf("Error: account not found.\n");
}

void print_accounts() {
  printf("Account Number\tName\tBalance\n");
  for (int i = 0; i < num_accounts; i++) {
    printf("%d\t\t%s\t%.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
  }
}

int main() {
  // Create some accounts
  create_account(12345, "John Smith", 1000.00);
  create_account(67890, "Jane Doe", 500.00);

  // Deposit into an account
  deposit(12345, 200.00);

  // Withdraw from an account
  withdraw(67890, 100.00);

  // Print all accounts
  print_accounts();

  return 0;
}