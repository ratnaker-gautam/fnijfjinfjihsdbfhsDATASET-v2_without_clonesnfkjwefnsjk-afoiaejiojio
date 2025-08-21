//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>

#define MAX_CUSTOMERS 10

typedef struct customer {
  char name[20];
  int account_number;
  double balance;
} customer;

customer customers[MAX_CUSTOMERS];

void deposit(int account_number, double amount) {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].account_number == account_number) {
      customers[i].balance += amount;
    }
  }
}

void withdraw(int account_number, double amount) {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].account_number == account_number) {
      if (amount <= customers[i].balance) {
        customers[i].balance -= amount;
      } else {
        printf("Insufficient funds.\n");
      }
    }
  }
}

int main() {
  // Initialize customers
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    customers[i].account_number = -1;
  }

  // Deposit and withdraw transactions
  deposit(1234, 100);
  withdraw(1234, 50);
  deposit(5678, 200);
  withdraw(5678, 100);

  // Print customer balances
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].account_number != -1) {
      printf("Name: %s, Account Number: %d, Balance: %.2lf\n", customers[i].name, customers[i].account_number, customers[i].balance);
    }
  }

  return 0;
}