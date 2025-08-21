//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: happy
// C Personal Finance Planner
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define BUFFER_SIZE 256

typedef struct {
  char name[BUFFER_SIZE];
  float balance;
  float income;
  float expenses;
  float savings;
} Account;

void print_account(Account *account) {
  printf("Name: %s\n", account->name);
  printf("Balance: $%.2f\n", account->balance);
  printf("Income: $%.2f\n", account->income);
  printf("Expenses: $%.2f\n", account->expenses);
  printf("Savings: $%.2f\n", account->savings);
}

void add_income(Account *account, float amount) {
  account->income += amount;
  account->balance += amount;
}

void add_expense(Account *account, float amount) {
  account->expenses += amount;
  account->balance -= amount;
}

void save_savings(Account *account, float amount) {
  account->savings += amount;
  account->balance -= amount;
}

void print_planner(Account *account) {
  printf("Personal Finance Planner\n");
  printf("-----------------------\n");
  printf("Name: %s\n", account->name);
  printf("Balance: $%.2f\n", account->balance);
  printf("Income: $%.2f\n", account->income);
  printf("Expenses: $%.2f\n", account->expenses);
  printf("Savings: $%.2f\n", account->savings);
  printf("-----------------------\n");
}

int main() {
  Account account;
  strcpy(account.name, "John Doe");
  account.balance = 0;
  account.income = 0;
  account.expenses = 0;
  account.savings = 0;

  print_account(&account);

  add_income(&account, 1000);
  print_account(&account);

  add_expense(&account, 500);
  print_account(&account);

  save_savings(&account, 100);
  print_account(&account);

  print_planner(&account);

  return 0;
}