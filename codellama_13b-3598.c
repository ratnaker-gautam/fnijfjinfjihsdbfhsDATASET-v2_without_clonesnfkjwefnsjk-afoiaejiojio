//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: accurate
// Banking Record System Example Program

#include <stdio.h>
#include <string.h>

// Structure to store bank account information
struct Account {
  char name[256];
  int account_number;
  float balance;
};

// Function to print bank account information
void print_account_info(struct Account *account) {
  printf("Name: %s\n", account->name);
  printf("Account Number: %d\n", account->account_number);
  printf("Balance: %f\n", account->balance);
}

// Function to deposit money into bank account
void deposit_money(struct Account *account, float amount) {
  account->balance += amount;
}

// Function to withdraw money from bank account
void withdraw_money(struct Account *account, float amount) {
  if (amount > account->balance) {
    printf("Insufficient funds\n");
  } else {
    account->balance -= amount;
  }
}

// Function to transfer money between bank accounts
void transfer_money(struct Account *src_account, struct Account *dst_account, float amount) {
  if (amount > src_account->balance) {
    printf("Insufficient funds\n");
  } else {
    src_account->balance -= amount;
    dst_account->balance += amount;
  }
}

int main() {
  // Create two bank accounts
  struct Account account1 = {"John Doe", 12345, 1000.0};
  struct Account account2 = {"Jane Doe", 67890, 2000.0};

  // Print initial bank account information
  print_account_info(&account1);
  print_account_info(&account2);

  // Deposit money into account1
  deposit_money(&account1, 500.0);
  printf("New balance: %f\n", account1.balance);

  // Withdraw money from account1
  withdraw_money(&account1, 200.0);
  printf("New balance: %f\n", account1.balance);

  // Transfer money between accounts
  transfer_money(&account1, &account2, 100.0);
  printf("New balance: %f\n", account1.balance);
  printf("New balance: %f\n", account2.balance);

  return 0;
}