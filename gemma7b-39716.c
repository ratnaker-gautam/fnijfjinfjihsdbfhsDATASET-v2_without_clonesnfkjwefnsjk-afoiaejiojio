//Gemma-7B DATASET v1.0 Category: Banking Record System ; Style: calm
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_TRANSACTIONS 1000

typedef struct customer {
  char name[50];
  int account_number;
  double balance;
} customer;

typedef struct transaction {
  int transaction_id;
  int customer_id;
  double amount;
  char type;
} transaction;

customer customers[MAX_CUSTOMERS];
transaction transactions[MAX_TRANSACTIONS];

void add_customer(char name[], int account_number, double balance) {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].account_number == 0) {
      strcpy(customers[i].name, name);
      customers[i].account_number = account_number;
      customers[i].balance = balance;
      return;
    }
  }

  printf("Error: Maximum number of customers reached.\n");
}

void add_transaction(int customer_id, double amount, char type) {
  for (int i = 0; i < MAX_TRANSACTIONS; i++) {
    if (transactions[i].transaction_id == 0) {
      transactions[i].transaction_id = i;
      transactions[i].customer_id = customer_id;
      transactions[i].amount = amount;
      transactions[i].type = type;
      return;
    }
  }

  printf("Error: Maximum number of transactions reached.\n");
}

void display_customer_balance(int account_number) {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].account_number == account_number) {
      printf("Balance: %lf\n", customers[i].balance);
      return;
    }
  }

  printf("Error: Customer not found.\n");
}

void display_transactions(int customer_id) {
  for (int i = 0; i < MAX_TRANSACTIONS; i++) {
    if (transactions[i].customer_id == customer_id) {
      printf("Transaction ID: %d, Amount: %lf, Type: %c\n", transactions[i].transaction_id, transactions[i].amount, transactions[i].type);
    }
  }

  printf("No transactions found.\n");
}

int main() {
  add_customer("John Doe", 123456, 1000.0);
  add_customer("Jane Doe", 654912, 2000.0);

  add_transaction(123456, 200.0, 'D');
  add_transaction(654912, 500.0, 'W');

  display_customer_balance(123456);
  display_transactions(123456);

  return 0;
}