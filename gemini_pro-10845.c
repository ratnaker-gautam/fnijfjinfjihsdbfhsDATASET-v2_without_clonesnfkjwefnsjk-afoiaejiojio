//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: accurate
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
  accounts[num_accounts].account_number = account_number;
  strcpy(accounts[num_accounts].name, name);
  accounts[num_accounts].balance = balance;
  num_accounts++;
}

void deposit(int account_number, double amount) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      accounts[i].balance += amount;
      return;
    }
  }

  printf("Account not found.\n");
}

void withdraw(int account_number, double amount) {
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

void print_account(int account_number) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      printf("Account number: %d\n", accounts[i].account_number);
      printf("Name: %s\n", accounts[i].name);
      printf("Balance: %.2f\n", accounts[i].balance);
      return;
    }
  }

  printf("Account not found.\n");
}

void print_all_accounts() {
  for (int i = 0; i < num_accounts; i++) {
    printf("Account number: %d\n", accounts[i].account_number);
    printf("Name: %s\n", accounts[i].name);
    printf("Balance: %.2f\n", accounts[i].balance);
    printf("\n");
  }
}

int main() {
  create_account(12345, "John Doe", 1000.00);
  create_account(54321, "Jane Doe", 500.00);

  deposit(12345, 500.00);
  withdraw(54321, 200.00);

  print_account(12345);
  printf("\n");
  print_account(54321);
  printf("\n");
  print_all_accounts();

  return 0;
}