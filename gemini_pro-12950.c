//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: medieval
#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int account_number;
  char *name;
  int balance;
} account_t;

void create_account(account_t *accounts, int *num_accounts, char *name, int balance) {
  accounts[*num_accounts].account_number = *num_accounts + 1;
  accounts[*num_accounts].name = name;
  accounts[*num_accounts].balance = balance;
  (*num_accounts)++;
}

void deposit(account_t *accounts, int num_accounts, int account_number, int amount) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      accounts[i].balance += amount;
      return;
    }
  }

  printf("Account not found.\n");
}

void withdraw(account_t *accounts, int num_accounts, int account_number, int amount) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      if (accounts[i].balance >= amount) {
        accounts[i].balance -= amount;
        return;
      } else {
        printf("Insufficient funds.\n");
        return;
      }
    }
  }

  printf("Account not found.\n");
}

void print_account(account_t account) {
  printf("Account Number: %d\n", account.account_number);
  printf("Name: %s\n", account.name);
  printf("Balance: %d\n", account.balance);
}

void print_all_accounts(account_t *accounts, int num_accounts) {
  for (int i = 0; i < num_accounts; i++) {
    print_account(accounts[i]);
    printf("\n");
  }
}

int main() {
  account_t accounts[100];
  int num_accounts = 0;

  // Create some accounts
  create_account(accounts, &num_accounts, "Sir Reginald", 100);
  create_account(accounts, &num_accounts, "Lady Guinevere", 200);
  create_account(accounts, &num_accounts, "Sir Lancelot", 300);

  // Deposit some money
  deposit(accounts, num_accounts, 1, 50);
  deposit(accounts, num_accounts, 2, 100);
  deposit(accounts, num_accounts, 3, 150);

  // Withdraw some money
  withdraw(accounts, num_accounts, 1, 25);
  withdraw(accounts, num_accounts, 2, 50);
  withdraw(accounts, num_accounts, 3, 75);

  // Print all accounts
  print_all_accounts(accounts, num_accounts);

  return 0;
}