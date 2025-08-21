//Code Llama-13B DATASET v1.0 Category: Personal Finance Planner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structures
typedef struct {
  char name[50];
  int balance;
} Account;

typedef struct {
  char name[50];
  int amount;
  char category[50];
} Transaction;

// Function prototypes
void print_menu();
void print_accounts(Account* accounts, int num_accounts);
void print_transactions(Transaction* transactions, int num_transactions);
void add_account(Account* accounts, int* num_accounts);
void add_transaction(Transaction* transactions, int* num_transactions);
void remove_account(Account* accounts, int* num_accounts);
void remove_transaction(Transaction* transactions, int* num_transactions);

int main() {
  Account accounts[50];
  int num_accounts = 0;
  Transaction transactions[50];
  int num_transactions = 0;

  // Initialize accounts and transactions
  strcpy(accounts[0].name, "Checking");
  accounts[0].balance = 1000;
  num_accounts++;

  strcpy(accounts[1].name, "Savings");
  accounts[1].balance = 2000;
  num_accounts++;

  strcpy(transactions[0].name, "Payment");
  transactions[0].amount = 500;
  strcpy(transactions[0].category, "Bills");
  num_transactions++;

  strcpy(transactions[1].name, "Deposit");
  transactions[1].amount = 1000;
  strcpy(transactions[1].category, "Investment");
  num_transactions++;

  // Main menu
  print_menu();
  char input;
  while ((input = getchar()) != 'q') {
    switch (input) {
      case 'a':
        add_account(accounts, &num_accounts);
        break;
      case 't':
        add_transaction(transactions, &num_transactions);
        break;
      case 'r':
        remove_account(accounts, &num_accounts);
        break;
      case 's':
        remove_transaction(transactions, &num_transactions);
        break;
      case 'd':
        print_accounts(accounts, num_accounts);
        break;
      case 'p':
        print_transactions(transactions, num_transactions);
        break;
      default:
        printf("Invalid input\n");
        break;
    }
  }

  return 0;
}

void print_menu() {
  printf("Welcome to the Personal Finance Planner!\n");
  printf("====================================\n");
  printf("a - Add an account\n");
  printf("t - Add a transaction\n");
  printf("r - Remove an account\n");
  printf("s - Remove a transaction\n");
  printf("d - Display accounts\n");
  printf("p - Display transactions\n");
  printf("q - Quit\n");
}

void print_accounts(Account* accounts, int num_accounts) {
  printf("Accounts:\n");
  for (int i = 0; i < num_accounts; i++) {
    printf("%s: %d\n", accounts[i].name, accounts[i].balance);
  }
}

void print_transactions(Transaction* transactions, int num_transactions) {
  printf("Transactions:\n");
  for (int i = 0; i < num_transactions; i++) {
    printf("%s: %d (%s)\n", transactions[i].name, transactions[i].amount, transactions[i].category);
  }
}

void add_account(Account* accounts, int* num_accounts) {
  printf("Adding an account...\n");
  printf("Enter the account name: ");
  scanf("%s", accounts[*num_accounts].name);
  printf("Enter the initial balance: ");
  scanf("%d", &accounts[*num_accounts].balance);
  (*num_accounts)++;
  printf("Account added successfully!\n");
}

void add_transaction(Transaction* transactions, int* num_transactions) {
  printf("Adding a transaction...\n");
  printf("Enter the transaction name: ");
  scanf("%s", transactions[*num_transactions].name);
  printf("Enter the transaction amount: ");
  scanf("%d", &transactions[*num_transactions].amount);
  printf("Enter the transaction category: ");
  scanf("%s", transactions[*num_transactions].category);
  (*num_transactions)++;
  printf("Transaction added successfully!\n");
}

void remove_account(Account* accounts, int* num_accounts) {
  printf("Removing an account...\n");
  printf("Enter the account name: ");
  scanf("%s", accounts[*num_accounts].name);
  (*num_accounts)--;
  printf("Account removed successfully!\n");
}

void remove_transaction(Transaction* transactions, int* num_transactions) {
  printf("Removing a transaction...\n");
  printf("Enter the transaction name: ");
  scanf("%s", transactions[*num_transactions].name);
  (*num_transactions)--;
  printf("Transaction removed successfully!\n");
}