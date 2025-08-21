//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: intelligent
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of customers and accounts
#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 1000

// Define the structure of a customer
typedef struct {
    char name[50];
    char address[100];
    char phone[20];
    int num_accounts;
    int account_ids[MAX_ACCOUNTS];
} customer;

// Define the structure of an account
typedef struct {
    int id;
    double balance;
    int customer_id;
} account;

// Define the array of customers
customer customers[MAX_CUSTOMERS];

// Define the array of accounts
account accounts[MAX_ACCOUNTS];

// Initialize the number of customers and accounts
int num_customers = 0;
int num_accounts = 0;

// Function to add a new customer
void add_customer(char *name, char *address, char *phone) {
    // Check if the maximum number of customers has been reached
    if (num_customers == MAX_CUSTOMERS) {
        printf("Error: Maximum number of customers reached.\n");
        return;
    }

    // Create a new customer
    customer new_customer;
    strcpy(new_customer.name, name);
    strcpy(new_customer.address, address);
    strcpy(new_customer.phone, phone);
    new_customer.num_accounts = 0;

    // Add the new customer to the array of customers
    customers[num_customers] = new_customer;

    // Increment the number of customers
    num_customers++;
}

// Function to add a new account
void add_account(int customer_id, double balance) {
    // Check if the maximum number of accounts has been reached
    if (num_accounts == MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    // Create a new account
    account new_account;
    new_account.id = num_accounts;
    new_account.balance = balance;
    new_account.customer_id = customer_id;

    // Add the new account to the array of accounts
    accounts[num_accounts] = new_account;

    // Increment the number of accounts
    num_accounts++;

    // Add the account ID to the customer's array of account IDs
    customers[customer_id].account_ids[customers[customer_id].num_accounts] = num_accounts - 1;

    // Increment the customer's number of accounts
    customers[customer_id].num_accounts++;
}

// Function to deposit money into an account
void deposit_money(int account_id, double amount) {
    // Check if the account ID is valid
    if (account_id < 0 || account_id >= num_accounts) {
        printf("Error: Invalid account ID.\n");
        return;
    }

    // Deposit the money into the account
    accounts[account_id].balance += amount;
}

// Function to withdraw money from an account
void withdraw_money(int account_id, double amount) {
    // Check if the account ID is valid
    if (account_id < 0 || account_id >= num_accounts) {
        printf("Error: Invalid account ID.\n");
        return;
    }

    // Check if the account has enough money
    if (accounts[account_id].balance < amount) {
        printf("Error: Insufficient funds.\n");
        return;
    }

    // Withdraw the money from the account
    accounts[account_id].balance -= amount;
}

// Function to transfer money between accounts
void transfer_money(int from_account_id, int to_account_id, double amount) {
    // Check if the account IDs are valid
    if (from_account_id < 0 || from_account_id >= num_accounts || to_account_id < 0 || to_account_id >= num_accounts) {
        printf("Error: Invalid account ID.\n");
        return;
    }

    // Check if the from account has enough money
    if (accounts[from_account_id].balance < amount) {
        printf("Error: Insufficient funds.\n");
        return;
    }

    // Transfer the money from the from account to the to account
    accounts[from_account_id].balance -= amount;
    accounts[to_account_id].balance += amount;
}

// Function to print the details of a customer
void print_customer(int customer_id) {
    // Check if the customer ID is valid
    if (customer_id < 0 || customer_id >= num_customers) {
        printf("Error: Invalid customer ID.\n");
        return;
    }

    // Print the customer's details
    printf("Customer ID: %d\n", customer_id);
    printf("Name: %s\n", customers[customer_id].name);
    printf("Address: %s\n", customers[customer_id].address);
    printf("Phone: %s\n", customers[customer_id].phone);
    printf("Number of accounts: %d\n", customers[customer_id].num_accounts);

    // Print the customer's account details
    for (int i = 0; i < customers[customer_id].num_accounts; i++) {
        printf("Account ID: %d\n", accounts[customers[customer_id].account_ids[i]].id);
        printf("Balance: %.2f\n", accounts[customers[customer_id].account_ids[i]].balance);
    }
}

// Function to print the details of all customers
void print_all_customers() {
    // Print the details of each customer
    for (int i = 0; i < num_customers; i++) {
        print_customer(i);
        printf("\n");
    }
}

// Main function
int main() {
    // Add some sample customers and accounts
    add_customer("John Smith", "123 Main Street", "555-1212");
    add_account(0, 1000.00);
    add_account(0, 500.00);
    add_customer("Jane Doe", "456 Elm Street", "555-1213");
    add_account(1, 2000.00);
    add_account(1, 1000.00);

    // Print the details of all customers
    print_all_customers();

    // Deposit money into an account
    deposit_money(0, 100.00);

    // Withdraw money from an account
    withdraw_money(1, 500.00);

    // Transfer money between accounts
    transfer_money(0, 1, 200.00);

    // Print the details of all customers again
    print_all_customers();

    return 0;
}