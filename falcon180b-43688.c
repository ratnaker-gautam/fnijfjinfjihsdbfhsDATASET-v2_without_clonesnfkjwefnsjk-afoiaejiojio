//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

struct Account {
  int accountNumber;
  char name[MAX_NAME_LENGTH];
  int balance;
  int transactionCount;
};

struct Transaction {
  char description[MAX_AMOUNT_LENGTH];
  int amount;
};

int accountCount = 0;
struct Account accounts[MAX_ACCOUNTS];
int transactionCount = 0;
struct Transaction transactions[MAX_TRANSACTIONS];

void createAccount(int accountNumber, char* name, int balance) {
  accounts[accountCount].accountNumber = accountNumber;
  strncpy(accounts[accountCount].name, name, MAX_NAME_LENGTH);
  accounts[accountCount].balance = balance;
  accounts[accountCount].transactionCount = 0;
  accountCount++;
}

int findAccount(int accountNumber) {
  for (int i = 0; i < accountCount; i++) {
    if (accounts[i].accountNumber == accountNumber) {
      return i;
    }
  }
  return -1;
}

void deposit(int accountNumber, int amount) {
  int index = findAccount(accountNumber);
  if (index!= -1) {
    accounts[index].balance += amount;
    accounts[index].transactionCount++;
    createTransaction(accountNumber, "Deposit", amount);
  } else {
    printf("Account not found.\n");
  }
}

void withdraw(int accountNumber, int amount) {
  int index = findAccount(accountNumber);
  if (index!= -1) {
    if (amount > accounts[index].balance) {
      printf("Insufficient funds.\n");
    } else {
      accounts[index].balance -= amount;
      accounts[index].transactionCount++;
      createTransaction(accountNumber, "Withdrawal", amount);
    }
  } else {
    printf("Account not found.\n");
  }
}

void createTransaction(int accountNumber, char* description, int amount) {
  int index = transactionCount;
  transactions[index].description[0] = '\0';
  strncpy(transactions[index].description, description, MAX_AMOUNT_LENGTH);
  transactions[index].amount = amount;
  transactionCount++;
}

void viewTransactions(int accountNumber) {
  int index = findAccount(accountNumber);
  if (index!= -1) {
    printf("Account number: %d\n", accounts[index].accountNumber);
    printf("Name: %s\n", accounts[index].name);
    printf("Balance: $%d\n", accounts[index].balance);
    printf("Transactions:\n");
    for (int i = 0; i < accounts[index].transactionCount; i++) {
      printf("%d. %s: $%d\n", i+1, transactions[i].description, transactions[i].amount);
    }
  } else {
    printf("Account not found.\n");
  }
}

int main() {
  createAccount(12345, "John Doe", 1000);
  createAccount(67890, "Jane Doe", 500);
  deposit(12345, 200);
  withdraw(67890, 50);
  viewTransactions(12345);
  viewTransactions(67890);
  return 0;
}