//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: lively
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of customers and accounts
#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 1000

// Define the account types
#define SAVINGS 1
#define CHECKING 2
#define LOAN 3

// Define the customer structure
typedef struct {
    char name[50];
    int age;
    char address[100];
    char phone[20];
    int num_accounts;
    int accounts[MAX_ACCOUNTS];
} customer;

// Define the account structure
typedef struct {
    int account_number;
    int account_type;
    double balance;
} account;

// Define the bank structure
typedef struct {
    customer customers[MAX_CUSTOMERS];
    account accounts[MAX_ACCOUNTS];
    int num_customers;
    int num_accounts;
} bank;

// Create a new bank
bank* create_bank() {
    bank* b = (bank*)malloc(sizeof(bank));
    b->num_customers = 0;
    b->num_accounts = 0;
    return b;
}

// Add a new customer to the bank
void add_customer(bank* b, customer* c) {
    b->customers[b->num_customers] = *c;
    b->num_customers++;
}

// Add a new account to the bank
void add_account(bank* b, account* a) {
    b->accounts[b->num_accounts] = *a;
    b->num_accounts++;
}

// Get a customer by their name
customer* get_customer_by_name(bank* b, char* name) {
    for (int i = 0; i < b->num_customers; i++) {
        if (strcmp(b->customers[i].name, name) == 0) {
            return &b->customers[i];
        }
    }
    return NULL;
}

// Get an account by its account number
account* get_account_by_number(bank* b, int account_number) {
    for (int i = 0; i < b->num_accounts; i++) {
        if (b->accounts[i].account_number == account_number) {
            return &b->accounts[i];
        }
    }
    return NULL;
}

// Deposit money into an account
void deposit_money(bank* b, int account_number, double amount) {
    account* a = get_account_by_number(b, account_number);
    if (a != NULL) {
        a->balance += amount;
    }
}

// Withdraw money from an account
void withdraw_money(bank* b, int account_number, double amount) {
    account* a = get_account_by_number(b, account_number);
    if (a != NULL) {
        if (a->balance >= amount) {
            a->balance -= amount;
        }
    }
}

// Transfer money between two accounts
void transfer_money(bank* b, int from_account_number, int to_account_number, double amount) {
    account* from_account = get_account_by_number(b, from_account_number);
    account* to_account = get_account_by_number(b, to_account_number);
    if (from_account != NULL && to_account != NULL) {
        if (from_account->balance >= amount) {
            from_account->balance -= amount;
            to_account->balance += amount;
        }
    }
}

// Print the bank's records
void print_bank_records(bank* b) {
    printf("Customers:\n");
    for (int i = 0; i < b->num_customers; i++) {
        printf("%s\n", b->customers[i].name);
    }
    printf("Accounts:\n");
    for (int i = 0; i < b->num_accounts; i++) {
        printf("%d %d %.2f\n", b->accounts[i].account_number, b->accounts[i].account_type, b->accounts[i].balance);
    }
}

// Free the memory allocated for the bank
void free_bank(bank* b) {
    free(b);
}

int main() {
    // Create a new bank
    bank* b = create_bank();

    // Add some customers to the bank
    customer c1 = {"Alice", 25, "123 Main Street", "555-1212", 2};
    add_customer(b, &c1);
    customer c2 = {"Bob", 30, "456 Elm Street", "555-1213", 1};
    add_customer(b, &c2);

    // Add some accounts to the bank
    account a1 = {12345, SAVINGS, 1000.00};
    add_account(b, &a1);
    account a2 = {54321, CHECKING, 500.00};
    add_account(b, &a2);
    account a3 = {67890, LOAN, 10000.00};
    add_account(b, &a3);

    // Deposit some money into an account
    deposit_money(b, 12345, 100.00);

    // Withdraw some money from an account
    withdraw_money(b, 54321, 200.00);

    // Transfer some money between two accounts
    transfer_money(b, 12345, 67890, 500.00);

    // Print the bank's records
    print_bank_records(b);

    // Free the memory allocated for the bank
    free_bank(b);

    return 0;
}