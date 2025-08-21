//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: relaxed
// Banking Record System
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define struct for account
typedef struct {
  char name[50];
  char account_no[20];
  int balance;
} Account;

// Define struct for bank records
typedef struct {
  Account accounts[100];
  int num_accounts;
} BankRecords;

// Function to add a new account
void add_account(BankRecords *records, char *name, char *account_no, int balance) {
  // Check if the account number is already present
  for (int i = 0; i < records->num_accounts; i++) {
    if (strcmp(records->accounts[i].account_no, account_no) == 0) {
      printf("Account number already exists.\n");
      return;
    }
  }

  // Add the new account
  strcpy(records->accounts[records->num_accounts].name, name);
  strcpy(records->accounts[records->num_accounts].account_no, account_no);
  records->accounts[records->num_accounts].balance = balance;
  records->num_accounts++;

  printf("Account added successfully.\n");
}

// Function to display all accounts
void display_all_accounts(BankRecords *records) {
  printf("Accounts:\n");
  for (int i = 0; i < records->num_accounts; i++) {
    printf("%d. Name: %s, Account number: %s, Balance: %d\n", i + 1, records->accounts[i].name, records->accounts[i].account_no, records->accounts[i].balance);
  }
}

// Function to deposit money
void deposit_money(BankRecords *records, char *account_no, int amount) {
  // Check if the account number is present
  for (int i = 0; i < records->num_accounts; i++) {
    if (strcmp(records->accounts[i].account_no, account_no) == 0) {
      records->accounts[i].balance += amount;
      printf("Money deposited successfully.\n");
      return;
    }
  }

  printf("Account number not found.\n");
}

// Function to withdraw money
void withdraw_money(BankRecords *records, char *account_no, int amount) {
  // Check if the account number is present
  for (int i = 0; i < records->num_accounts; i++) {
    if (strcmp(records->accounts[i].account_no, account_no) == 0) {
      if (records->accounts[i].balance >= amount) {
        records->accounts[i].balance -= amount;
        printf("Money withdrawn successfully.\n");
        return;
      }
      else {
        printf("Insufficient balance.\n");
        return;
      }
    }
  }

  printf("Account number not found.\n");
}

int main() {
  BankRecords records;
  records.num_accounts = 0;

  // Add accounts
  add_account(&records, "John Doe", "1234567890", 1000);
  add_account(&records, "Jane Doe", "9876543210", 2000);

  // Display all accounts
  display_all_accounts(&records);

  // Deposit money
  deposit_money(&records, "1234567890", 500);

  // Withdraw money
  withdraw_money(&records, "1234567890", 200);

  // Display all accounts
  display_all_accounts(&records);

  return 0;
}