//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
  char name[50];
  int account_number;
  double balance;
} account;

account accounts[100];
int num_accounts = 0;

void create_account(char *name, int account_number, double balance) {
  strcpy(accounts[num_accounts].name, name);
  accounts[num_accounts].account_number = account_number;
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
      if (accounts[i].balance >= amount) {
        accounts[i].balance -= amount;
      } else {
        printf("Insufficient funds\n");
      }
      break;
    }
  }
}

void transfer(int from_account_number, int to_account_number, double amount) {
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == from_account_number) {
      if (accounts[i].balance >= amount) {
        accounts[i].balance -= amount;
        for (int j = 0; j < num_accounts; j++) {
          if (accounts[j].account_number == to_account_number) {
            accounts[j].balance += amount;
            break;
          }
        }
      } else {
        printf("Insufficient funds\n");
      }
      break;
    }
  }
}

void print_accounts() {
  for (int i = 0; i < num_accounts; i++) {
    printf("%s %d %.2f\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
  }
}

int main() {
  create_account("John Doe", 123456789, 1000.00);
  create_account("Jane Doe", 987654321, 2000.00);

  deposit(123456789, 500.00);
  withdraw(987654321, 300.00);

  transfer(123456789, 987654321, 200.00);

  print_accounts();

  return 0;
}