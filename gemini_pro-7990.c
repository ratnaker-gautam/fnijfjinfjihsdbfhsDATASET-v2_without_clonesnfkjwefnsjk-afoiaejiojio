//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 1000

// Customer structure
typedef struct customer {
  int id;
  char name[50];
  char address[100];
  char phone[20];
  double balance;
} customer_t;

// Account structure
typedef struct account {
  int id;
  int customer_id;
  char type[20];
  double balance;
} account_t;

// Global variables
customer_t customers[MAX_CUSTOMERS];
account_t accounts[MAX_ACCOUNTS];

// Function prototypes
void create_customer(int id, char *name, char *address, char *phone, double balance);
void create_account(int id, int customer_id, char *type, double balance);
void deposit(int account_id, double amount);
void withdraw(int account_id, double amount);
void transfer(int from_account_id, int to_account_id, double amount);
void print_customer(int id);
void print_account(int id);
void print_all_customers();
void print_all_accounts();

// Main function
int main() {
  // Create a few customers
  create_customer(1, "John Doe", "123 Main Street", "555-123-4567", 1000.00);
  create_customer(2, "Jane Smith", "456 Oak Street", "555-234-5678", 2000.00);
  create_customer(3, "Bill Jones", "789 Maple Street", "555-345-6789", 3000.00);

  // Create a few accounts
  create_account(1, 1, "checking", 1000.00);
  create_account(2, 1, "savings", 2000.00);
  create_account(3, 2, "checking", 2000.00);
  create_account(4, 2, "savings", 3000.00);
  create_account(5, 3, "checking", 3000.00);
  create_account(6, 3, "savings", 4000.00);

  // Deposit some money into a few accounts
  deposit(1, 100.00);
  deposit(2, 200.00);
  deposit(3, 300.00);

  // Withdraw some money from a few accounts
  withdraw(1, 50.00);
  withdraw(2, 100.00);
  withdraw(3, 150.00);

  // Transfer some money between accounts
  transfer(1, 2, 100.00);
  transfer(2, 3, 200.00);
  transfer(3, 1, 300.00);

  // Print all customers
  print_all_customers();

  // Print all accounts
  print_all_accounts();

  return 0;
}

// Create a customer
void create_customer(int id, char *name, char *address, char *phone, double balance) {
  customers[id].id = id;
  strcpy(customers[id].name, name);
  strcpy(customers[id].address, address);
  strcpy(customers[id].phone, phone);
  customers[id].balance = balance;
}

// Create an account
void create_account(int id, int customer_id, char *type, double balance) {
  accounts[id].id = id;
  accounts[id].customer_id = customer_id;
  strcpy(accounts[id].type, type);
  accounts[id].balance = balance;
}

// Deposit money into an account
void deposit(int account_id, double amount) {
  accounts[account_id].balance += amount;
}

// Withdraw money from an account
void withdraw(int account_id, double amount) {
  if (amount <= accounts[account_id].balance) {
    accounts[account_id].balance -= amount;
  } else {
    printf("Insufficient funds\n");
  }
}

// Transfer money between accounts
void transfer(int from_account_id, int to_account_id, double amount) {
  if (amount <= accounts[from_account_id].balance) {
    accounts[from_account_id].balance -= amount;
    accounts[to_account_id].balance += amount;
  } else {
    printf("Insufficient funds\n");
  }
}

// Print customer details
void print_customer(int id) {
  printf("Customer ID: %d\n", customers[id].id);
  printf("Customer Name: %s\n", customers[id].name);
  printf("Customer Address: %s\n", customers[id].address);
  printf("Customer Phone: %s\n", customers[id].phone);
  printf("Customer Balance: %.2f\n", customers[id].balance);
}

// Print account details
void print_account(int id) {
  printf("Account ID: %d\n", accounts[id].id);
  printf("Account Customer ID: %d\n", accounts[id].customer_id);
  printf("Account Type: %s\n", accounts[id].type);
  printf("Account Balance: %.2f\n", accounts[id].balance);
}

// Print all customers
void print_all_customers() {
  for (int i = 0; i < MAX_CUSTOMERS; i++) {
    if (customers[i].id != 0) {
      print_customer(i);
      printf("\n");
    }
  }
}

// Print all accounts
void print_all_accounts() {
  for (int i = 0; i < MAX_ACCOUNTS; i++) {
    if (accounts[i].id != 0) {
      print_account(i);
      printf("\n");
    }
  }
}