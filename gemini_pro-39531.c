//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: curious
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Customer structure
typedef struct customer {
  char name[50];
  int account_number;
  double balance;
} customer_t;

// Array of customers
customer_t customers[100];

// Number of customers
int num_customers = 0;

// Function to add a new customer
void add_customer(char *name, int account_number, double balance) {
  // Check if the array is full
  if (num_customers >= 100) {
    printf("Error: Array is full.\n");
    return;
  }

  // Add the new customer to the array
  strcpy(customers[num_customers].name, name);
  customers[num_customers].account_number = account_number;
  customers[num_customers].balance = balance;

  // Increment the number of customers
  num_customers++;
}

// Function to find a customer by account number
customer_t *find_customer(int account_number) {
  // Loop through the array of customers
  for (int i = 0; i < num_customers; i++) {
    // Check if the account number matches
    if (customers[i].account_number == account_number) {
      // Return the customer
      return &customers[i];
    }
  }

  // Return NULL if the customer was not found
  return NULL;
}

// Function to deposit money into an account
void deposit_money(int account_number, double amount) {
  // Find the customer by account number
  customer_t *customer = find_customer(account_number);

  // Check if the customer was found
  if (customer == NULL) {
    printf("Error: Customer not found.\n");
    return;
  }

  // Deposit the money into the account
  customer->balance += amount;
}

// Function to withdraw money from an account
void withdraw_money(int account_number, double amount) {
  // Find the customer by account number
  customer_t *customer = find_customer(account_number);

  // Check if the customer was found
  if (customer == NULL) {
    printf("Error: Customer not found.\n");
    return;
  }

  // Check if the customer has enough money
  if (customer->balance < amount) {
    printf("Error: Insufficient funds.\n");
    return;
  }

  // Withdraw the money from the account
  customer->balance -= amount;
}

// Function to print the customer's information
void print_customer(customer_t *customer) {
  printf("Name: %s\n", customer->name);
  printf("Account number: %d\n", customer->account_number);
  printf("Balance: %.2f\n", customer->balance);
}

// Main function
int main() {
  // Add some sample customers
  add_customer("John Doe", 123456789, 1000.00);
  add_customer("Jane Doe", 987654321, 2000.00);
  add_customer("Peter Pan", 111111111, 3000.00);

  // Deposit money into an account
  deposit_money(123456789, 100.00);

  // Withdraw money from an account
  withdraw_money(987654321, 200.00);

  // Print the customer's information
  print_customer(find_customer(123456789));

  return 0;
}