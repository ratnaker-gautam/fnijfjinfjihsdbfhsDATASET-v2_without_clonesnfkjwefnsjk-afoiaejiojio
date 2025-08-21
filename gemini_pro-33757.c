//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: detailed
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of customers
#define MAX_CUSTOMERS 100

// Define the account structure
typedef struct {
    int account_number;
    char name[50];
    double balance;
} account_t;

// Define the customer structure
typedef struct {
    int customer_id;
    char name[50];
    account_t accounts[10];
    int num_accounts;
} customer_t;

// Define the bank structure
typedef struct {
    customer_t customers[MAX_CUSTOMERS];
    int num_customers;
} bank_t;

// Create a new bank
bank_t* create_bank() {
    bank_t* bank = malloc(sizeof(bank_t));
    bank->num_customers = 0;
    return bank;
}

// Create a new customer
customer_t* create_customer(int customer_id, char* name) {
    customer_t* customer = malloc(sizeof(customer_t));
    customer->customer_id = customer_id;
    strcpy(customer->name, name);
    customer->num_accounts = 0;
    return customer;
}

// Create a new account
account_t* create_account(int account_number, char* name, double balance) {
    account_t* account = malloc(sizeof(account_t));
    account->account_number = account_number;
    strcpy(account->name, name);
    account->balance = balance;
    return account;
}

// Add a customer to the bank
void add_customer(bank_t* bank, customer_t* customer) {
    bank->customers[bank->num_customers++] = *customer;
}

// Add an account to a customer
void add_account(customer_t* customer, account_t* account) {
    customer->accounts[customer->num_accounts++] = *account;
}

// Get a customer by their ID
customer_t* get_customer_by_id(bank_t* bank, int customer_id) {
    for (int i = 0; i < bank->num_customers; i++) {
        if (bank->customers[i].customer_id == customer_id) {
            return &bank->customers[i];
        }
    }
    return NULL;
}

// Get an account by its number
account_t* get_account_by_number(customer_t* customer, int account_number) {
    for (int i = 0; i < customer->num_accounts; i++) {
        if (customer->accounts[i].account_number == account_number) {
            return &customer->accounts[i];
        }
    }
    return NULL;
}

// Deposit money into an account
void deposit_money(account_t* account, double amount) {
    account->balance += amount;
}

// Withdraw money from an account
void withdraw_money(account_t* account, double amount) {
    account->balance -= amount;
}

// Print the bank's records
void print_bank_records(bank_t* bank) {
    for (int i = 0; i < bank->num_customers; i++) {
        customer_t* customer = &bank->customers[i];
        printf("Customer: %s (%d)\n", customer->name, customer->customer_id);
        for (int j = 0; j < customer->num_accounts; j++) {
            account_t* account = &customer->accounts[j];
            printf("  Account: %s (%d) - Balance: %.2f\n", account->name, account->account_number, account->balance);
        }
    }
}

// Main function
int main() {
    // Create a new bank
    bank_t* bank = create_bank();

    // Add some customers to the bank
    customer_t* customer1 = create_customer(1, "John Doe");
    add_customer(bank, customer1);
    customer_t* customer2 = create_customer(2, "Jane Doe");
    add_customer(bank, customer2);

    // Add some accounts to the customers
    account_t* account1 = create_account(123456, "Checking", 1000.00);
    add_account(customer1, account1);
    account_t* account2 = create_account(654321, "Savings", 2000.00);
    add_account(customer1, account2);
    account_t* account3 = create_account(789012, "Checking", 1500.00);
    add_account(customer2, account3);
    account_t* account4 = create_account(456789, "Savings", 2500.00);
    add_account(customer2, account4);

    // Deposit some money into some accounts
    deposit_money(account1, 100.00);
    deposit_money(account3, 200.00);

    // Withdraw some money from some accounts
    withdraw_money(account2, 50.00);
    withdraw_money(account4, 100.00);

    // Print the bank's records
    print_bank_records(bank);

    return 0;
}