//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: modular
// Personal Finance Planner.c
// Author: [Your Name]
// Date: [Current Date]

#include <stdio.h>
#include <stdlib.h>

typedef struct {
  int id;
  char name[50];
  float balance;
} Account;

typedef struct {
  int id;
  char name[50];
  Account accounts[10];
} Bank;

void addAccount(Bank *bank, int id, char *name) {
  bank->accounts[id].id = id;
  strcpy(bank->accounts[id].name, name);
  bank->accounts[id].balance = 0.0;
}

void deposit(Bank *bank, int id, float amount) {
  bank->accounts[id].balance += amount;
}

void withdraw(Bank *bank, int id, float amount) {
  if (bank->accounts[id].balance >= amount) {
    bank->accounts[id].balance -= amount;
  } else {
    printf("Insufficient funds.\n");
  }
}

void displayAccounts(Bank *bank) {
  for (int i = 0; i < 10; i++) {
    printf("Account %d: %s\n", i, bank->accounts[i].name);
    printf("Balance: %.2f\n", bank->accounts[i].balance);
  }
}

int main() {
  Bank myBank;
  addAccount(&myBank, 1, "Checking");
  addAccount(&myBank, 2, "Savings");
  deposit(&myBank, 1, 100.00);
  deposit(&myBank, 2, 200.00);
  withdraw(&myBank, 1, 50.00);
  displayAccounts(&myBank);

  return 0;
}