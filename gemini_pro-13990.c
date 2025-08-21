//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: Alan Turing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of customers and accounts
#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 1000

// Define the customer structure
typedef struct customer {
    char name[50];
    char address[100];
    char phone[20];
    int num_accounts;
    int account_numbers[MAX_ACCOUNTS];
} customer;

// Define the account structure
typedef struct account {
    int account_number;
    double balance;
    char type[20];
} account;

// Define the bank structure
typedef struct bank {
    customer customers[MAX_CUSTOMERS];
    account accounts[MAX_ACCOUNTS];
    int num_customers;
    int num_accounts;
} bank;

// Function to create a new bank
bank* create_bank() {
    bank* new_bank = (bank*)malloc(sizeof(bank));
    new_bank->num_customers = 0;
    new_bank->num_accounts = 0;
    return new_bank;
}

// Function to add a new customer to the bank
void add_customer(bank* bank, customer* new_customer) {
    bank->customers[bank->num_customers] = *new_customer;
    bank->num_customers++;
}

// Function to add a new account to the bank
void add_account(bank* bank, account* new_account) {
    bank->accounts[bank->num_accounts] = *new_account;
    bank->num_accounts++;
}

// Function to find a customer by name
customer* find_customer_by_name(bank* bank, char* name) {
    for (int i = 0; i < bank->num_customers; i++) {
        if (strcmp(bank->customers[i].name, name) == 0) {
            return &bank->customers[i];
        }
    }
    return NULL;
}

// Function to find an account by number
account* find_account_by_number(bank* bank, int account_number) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            return &bank->accounts[i];
        }
    }
    return NULL;
}

// Function to deposit money into an account
void deposit_money(bank* bank, int account_number, double amount) {
    account* account = find_account_by_number(bank, account_number);
    if (account != NULL) {
        account->balance += amount;
    }
}

// Function to withdraw money from an account
void withdraw_money(bank* bank, int account_number, double amount) {
    account* account = find_account_by_number(bank, account_number);
    if (account != NULL) {
        if (account->balance >= amount) {
            account->balance -= amount;
        }
    }
}

// Function to transfer money between accounts
void transfer_money(bank* bank, int from_account_number, int to_account_number, double amount) {
    account* from_account = find_account_by_number(bank, from_account_number);
    account* to_account = find_account_by_number(bank, to_account_number);
    if (from_account != NULL && to_account != NULL) {
        if (from_account->balance >= amount) {
            from_account->balance -= amount;
            to_account->balance += amount;
        }
    }
}

// Function to print the customer's statement
void print_customer_statement(bank* bank, customer* customer) {
    printf("Customer Statement\n");
    printf("Name: %s\n", customer->name);
    printf("Address: %s\n", customer->address);
    printf("Phone: %s\n", customer->phone);
    printf("Accounts:\n");
    for (int i = 0; i < customer->num_accounts; i++) {
        account* account = find_account_by_number(bank, customer->account_numbers[i]);
        if (account != NULL) {
            printf(" - Account Number: %d\n", account->account_number);
            printf(" - Balance: %f\n", account->balance);
            printf(" - Type: %s\n", account->type);
        }
    }
}

// Function to print the bank's report
void print_bank_report(bank* bank) {
    printf("Bank Report\n");
    printf("Number of Customers: %d\n", bank->num_customers);
    printf("Number of Accounts: %d\n", bank->num_accounts);
    printf("Total Deposits: %f\n", 0.0);
    printf("Total Withdrawals: %f\n", 0.0);
    printf("Total Transfers: %d\n", 0);
}

// Main function
int main() {
    // Create a new bank
    bank* bank = create_bank();

    // Add some customers to the bank
    customer customer1 = {"John Doe", "123 Main Street", "555-1212", 2, {123456, 654321}};
    add_customer(bank, &customer1);
    customer customer2 = {"Jane Doe", "456 Elm Street", "555-1213", 1, {987654}};
    add_customer(bank, &customer2);

    // Add some accounts to the bank
    account account1 = {123456, 1000.0, "checking"};
    add_account(bank, &account1);
    account account2 = {654321, 2000.0, "savings"};
    add_account(bank, &account2);
    account account3 = {987654, 3000.0, "money market"};
    add_account(bank, &account3);

    // Deposit some money into an account
    deposit_money(bank, 123456, 500.0);

    // Withdraw some money from an account
    withdraw_money(bank, 654321, 100.0);

    // Transfer some money between accounts
    transfer_money(bank, 123456, 987654, 200.0);

    // Print the customer's statement
    customer* customer = find_customer_by_name(bank, "John Doe");
    if (customer != NULL) {
        print_customer_statement(bank, customer);
    }

    // Print the bank's report
    print_bank_report(bank);

    return 0;
}