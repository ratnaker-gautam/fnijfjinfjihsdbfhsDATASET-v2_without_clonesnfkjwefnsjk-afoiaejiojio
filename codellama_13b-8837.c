//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: real-life
/*
 * Banking Record System
 *
 * This program simulates a banking system where customers can
 * open accounts, deposit and withdraw money, and transfer funds
 * between accounts.
 */

#include <stdio.h>
#include <stdlib.h>

// Structure to represent a customer
typedef struct {
  char name[50];
  int account_number;
  float balance;
} Customer;

// Structure to represent a transaction
typedef struct {
  int account_number;
  float amount;
  char type; // 'd' for deposit, 'w' for withdrawal
} Transaction;

// Function to create a new customer
void create_customer(Customer* customer, char* name) {
  customer->account_number = rand() % 1000 + 1;
  customer->balance = 0;
  strcpy(customer->name, name);
}

// Function to deposit money into an account
void deposit(Customer* customer, float amount) {
  customer->balance += amount;
}

// Function to withdraw money from an account
void withdraw(Customer* customer, float amount) {
  customer->balance -= amount;
}

// Function to transfer funds between accounts
void transfer(Customer* source, Customer* destination, float amount) {
  source->balance -= amount;
  destination->balance += amount;
}

// Function to display the balance of an account
void display_balance(Customer* customer) {
  printf("Balance for account %d: $%.2f\n", customer->account_number, customer->balance);
}

// Function to display the transaction history of an account
void display_history(Transaction* transactions, int num_transactions) {
  for (int i = 0; i < num_transactions; i++) {
    if (transactions[i].type == 'd') {
      printf("Deposited $%.2f into account %d\n", transactions[i].amount, transactions[i].account_number);
    } else if (transactions[i].type == 'w') {
      printf("Withdrew $%.2f from account %d\n", transactions[i].amount, transactions[i].account_number);
    }
  }
}

int main() {
  // Create a customer
  Customer customer1;
  create_customer(&customer1, "John Doe");

  // Deposit $100 into the account
  deposit(&customer1, 100.00);

  // Withdraw $50 from the account
  withdraw(&customer1, 50.00);

  // Transfer $25 from account 1 to account 2
  Customer customer2;
  create_customer(&customer2, "Jane Doe");
  transfer(&customer1, &customer2, 25.00);

  // Display the balance of account 1
  display_balance(&customer1);

  // Display the transaction history of account 1
  Transaction transactions[10];
  transactions[0].account_number = customer1.account_number;
  transactions[0].amount = 100.00;
  transactions[0].type = 'd';
  transactions[1].account_number = customer1.account_number;
  transactions[1].amount = 50.00;
  transactions[1].type = 'w';
  transactions[2].account_number = customer1.account_number;
  transactions[2].amount = 25.00;
  transactions[2].type = 'd';
  display_history(transactions, 3);

  return 0;
}