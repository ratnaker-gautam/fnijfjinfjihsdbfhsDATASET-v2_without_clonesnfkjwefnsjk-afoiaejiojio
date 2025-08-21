//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: lively
#include <stdio.h>
#include <stdlib.h>

#define MAX_TRANSACTIONS 100

typedef struct {
  char *description;
  double amount;
  int type; // 0 = income, 1 = expense
} transaction_t;

transaction_t transactions[MAX_TRANSACTIONS];

int num_transactions = 0;

void add_transaction(char *description, double amount, int type) {
  if (num_transactions == MAX_TRANSACTIONS) {
    printf("Error: Too many transactions.\n");
    return;
  }

  transactions[num_transactions].description = description;
  transactions[num_transactions].amount = amount;
  transactions[num_transactions].type = type;

  num_transactions++;
}

void print_transactions() {
  printf("Transactions:\n");
  for (int i = 0; i < num_transactions; i++) {
    printf("  %s: %.2f\n", transactions[i].description, transactions[i].amount);
  }
}

double get_balance() {
  double balance = 0.0;

  for (int i = 0; i < num_transactions; i++) {
    if (transactions[i].type == 0) {
      balance += transactions[i].amount;
    } else {
      balance -= transactions[i].amount;
    }
  }

  return balance;
}

int main() {
  add_transaction("Salary", 1000.00, 0);
  add_transaction("Rent", -500.00, 1);
  add_transaction("Groceries", -100.00, 1);
  add_transaction("Savings", 200.00, 0);

  print_transactions();

  double balance = get_balance();

  printf("Balance: %.2f\n", balance);

  return 0;
}