//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of customers
#define MAX_CUSTOMERS 100

// Define the structure of a customer
typedef struct customer {
  char name[50];
  int account_number;
  double balance;
} customer;

// Define the array of customers
customer customers[MAX_CUSTOMERS];

// Define the number of customers
int num_customers = 0;

// Function to add a customer
void add_customer(char *name, int account_number, double balance) {
  // Check if the array of customers is full
  if (num_customers >= MAX_CUSTOMERS) {
    printf("The array of customers is full.\n");
    return;
  }

  // Add the customer to the array
  strcpy(customers[num_customers].name, name);
  customers[num_customers].account_number = account_number;
  customers[num_customers].balance = balance;

  // Increment the number of customers
  num_customers++;
}

// Function to deposit money into an account
void deposit_money(int account_number, double amount) {
  // Find the customer with the given account number
  int i;
  for (i = 0; i < num_customers; i++) {
    if (customers[i].account_number == account_number) {
      break;
    }
  }

  // Check if the customer was found
  if (i == num_customers) {
    printf("The customer with the given account number was not found.\n");
    return;
  }

  // Deposit the money into the account
  customers[i].balance += amount;
}

// Function to withdraw money from an account
void withdraw_money(int account_number, double amount) {
  // Find the customer with the given account number
  int i;
  for (i = 0; i < num_customers; i++) {
    if (customers[i].account_number == account_number) {
      break;
    }
  }

  // Check if the customer was found
  if (i == num_customers) {
    printf("The customer with the given account number was not found.\n");
    return;
  }

  // Withdraw the money from the account
  customers[i].balance -= amount;
}

// Function to print the customer's statement
void print_statement(int account_number) {
  // Find the customer with the given account number
  int i;
  for (i = 0; i < num_customers; i++) {
    if (customers[i].account_number == account_number) {
      break;
    }
  }

  // Check if the customer was found
  if (i == num_customers) {
    printf("The customer with the given account number was not found.\n");
    return;
  }

  // Print the customer's statement
  printf("Customer Name: %s\n", customers[i].name);
  printf("Account Number: %d\n", customers[i].account_number);
  printf("Balance: $%.2f\n", customers[i].balance);
}

// Main function
int main() {
  // Add some customers to the array
  add_customer("John Doe", 123456789, 1000.00);
  add_customer("Jane Doe", 987654321, 2000.00);
  add_customer("John Smith", 111222333, 3000.00);

  // Deposit some money into an account
  deposit_money(123456789, 100.00);

  // Withdraw some money from an account
  withdraw_money(987654321, 200.00);

  // Print the customer's statement
  print_statement(111222333);

  return 0;
}