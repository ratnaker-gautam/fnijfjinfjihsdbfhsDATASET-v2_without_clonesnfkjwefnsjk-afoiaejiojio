//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

struct customer {
  char name[20];
  int account_number;
  double balance;
};

struct customer customers[MAX_CUSTOMERS];

void deposit(int account_number, double amount) {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].account_number == account_number) {
      customers[i].balance += amount;
      printf("Deposit successful!\n");
      return;
    }
  }

  printf("Account not found!\n");
}

void withdraw(int account_number, double amount) {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].account_number == account_number) {
      if (amount <= customers[i].balance) {
        customers[i].balance -= amount;
        printf("Withdrawal successful!\n");
        return;
      }
    }
  }

  printf("Account not found or insufficient funds.\n");
}

int main() {
  deposit(1234, 200);
  withdraw(1234, 100);
  withdraw(5678, 50);

  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    printf("Name: %s, Account Number: %d, Balance: %.2lf\n", customers[i].name, customers[i].account_number, customers[i].balance);
  }

  return 0;
}