//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: artistic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of accounts and customers
#define MAX_ACCOUNTS 100
#define MAX_CUSTOMERS 100

// Define the data structures for the accounts and customers
typedef struct {
    int account_number;
    char *name;
    double balance;
} account;

typedef struct {
    int customer_id;
    char *name;
    account accounts[MAX_ACCOUNTS];
    int num_accounts;
} customer;

// Create an array of accounts
account accounts[MAX_ACCOUNTS];

// Create an array of customers
customer customers[MAX_CUSTOMERS];

// Initialize the accounts and customers
void init_accounts() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].account_number = 0;
        accounts[i].name = NULL;
        accounts[i].balance = 0.0;
    }
}

void init_customers() {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].customer_id = 0;
        customers[i].name = NULL;
        customers[i].num_accounts = 0;
    }
}

// Create a new account
account *create_account(char *name, double balance) {
    // Find an empty slot in the accounts array
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].account_number == 0) {
            // Create a new account
            accounts[i].account_number = i + 1;
            accounts[i].name = strdup(name);
            accounts[i].balance = balance;
            return &accounts[i];
        }
    }

    // No empty slots found
    return NULL;
}

// Create a new customer
customer *create_customer(char *name) {
    // Find an empty slot in the customers array
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].customer_id == 0) {
            // Create a new customer
            customers[i].customer_id = i + 1;
            customers[i].name = strdup(name);
            customers[i].num_accounts = 0;
            return &customers[i];
        }
    }

    // No empty slots found
    return NULL;
}

// Add an account to a customer
void add_account_to_customer(customer *customer, account *account) {
    // Add the account to the customer's accounts array
    customer->accounts[customer->num_accounts] = *account;
    customer->num_accounts++;
}

// Deposit money into an account
void deposit_money(account *account, double amount) {
    account->balance += amount;
}

// Withdraw money from an account
void withdraw_money(account *account, double amount) {
    account->balance -= amount;
}

// Print the details of an account
void print_account(account *account) {
    printf("Account number: %d\n", account->account_number);
    printf("Account name: %s\n", account->name);
    printf("Account balance: %f\n", account->balance);
}

// Print the details of a customer
void print_customer(customer *customer) {
    printf("Customer ID: %d\n", customer->customer_id);
    printf("Customer name: %s\n", customer->name);
    printf("Number of accounts: %d\n", customer->num_accounts);
    for (int i = 0; i < customer->num_accounts; i++) {
        print_account(&customer->accounts[i]);
    }
}

// Main function
int main() {
    // Initialize the accounts and customers
    init_accounts();
    init_customers();

    // Create a new customer
    customer *customer = create_customer("John Doe");

    // Create a new account for the customer
    account *account = create_account("Checking", 1000.0);

    // Add the account to the customer
    add_account_to_customer(customer, account);

    // Deposit money into the account
    deposit_money(account, 500.0);

    // Withdraw money from the account
    withdraw_money(account, 200.0);

    // Print the details of the customer
    print_customer(customer);

    return 0;
}