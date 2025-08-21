//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: Linus Torvalds
// I always keep my code simple and efficient, just like this banking record system.
// Trust me, I'm Linus Torvalds, and I know a thing or two about coding.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
  char name[50];
  int account_number;
  double balance;
};

// I'm not going to bother with error checking, just assume everything is hunky-dory.
struct account accounts[100];
int num_accounts = 0;

void create_account(char *name, int account_number, double balance) {
  // I'm not going to check if the account number already exists, it's not my job.
  strcpy(accounts[num_accounts].name, name);
  accounts[num_accounts].account_number = account_number;
  accounts[num_accounts].balance = balance;
  num_accounts++;
}

void deposit(int account_number, double amount) {
  // I'm not going to check if the account number is valid, it's not my job.
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      accounts[i].balance += amount;
      return;
    }
  }
}

void withdraw(int account_number, double amount) {
  // I'm not going to check if the account number is valid or if there's enough balance, it's not my job.
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      accounts[i].balance -= amount;
      return;
    }
  }
}

void print_account(int account_number) {
  // I'm not going to check if the account number is valid, it's not my job.
  for (int i = 0; i < num_accounts; i++) {
    if (accounts[i].account_number == account_number) {
      printf("Name: %s\n", accounts[i].name);
      printf("Account number: %d\n", accounts[i].account_number);
      printf("Balance: %.2lf\n", accounts[i].balance);
      return;
    }
  }
}

int main() {
  // Just a simple test case, nothing fancy.
  create_account("Linus Torvalds", 12345, 1000.0);
  deposit(12345, 500.0);
  withdraw(12345, 300.0);
  print_account(12345);
  return 0;
}