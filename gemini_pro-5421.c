//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: scalable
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
    int account_ids[MAX_ACCOUNTS];
} customer;

// Define the account structure
typedef struct account {
    int id;
    double balance;
    int customer_id;
} account;

// Define the bank structure
typedef struct bank {
    customer customers[MAX_CUSTOMERS];
    account accounts[MAX_ACCOUNTS];
    int num_customers;
    int num_accounts;
} bank;

// Create a new bank
bank *create_bank() {
    bank *new_bank = malloc(sizeof(bank));
    new_bank->num_customers = 0;
    new_bank->num_accounts = 0;
    return new_bank;
}

// Add a new customer to the bank
void add_customer(bank *bank, customer new_customer) {
    bank->customers[bank->num_customers] = new_customer;
    bank->num_customers++;
}

// Add a new account to the bank
void add_account(bank *bank, account new_account) {
    bank->accounts[bank->num_accounts] = new_account;
    bank->num_accounts++;
}

// Find a customer by their name
customer *find_customer_by_name(bank *bank, char *name) {
    for (int i = 0; i < bank->num_customers; i++) {
        if (strcmp(bank->customers[i].name, name) == 0) {
            return &bank->customers[i];
        }
    }
    return NULL;
}

// Find an account by its ID
account *find_account_by_id(bank *bank, int id) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].id == id) {
            return &bank->accounts[i];
        }
    }
    return NULL;
}

// Deposit money into an account
void deposit_money(bank *bank, int account_id, double amount) {
    account *account = find_account_by_id(bank, account_id);
    if (account != NULL) {
        account->balance += amount;
    }
}

// Withdraw money from an account
void withdraw_money(bank *bank, int account_id, double amount) {
    account *account = find_account_by_id(bank, account_id);
    if (account != NULL) {
        if (account->balance >= amount) {
            account->balance -= amount;
        }
    }
}

// Transfer money from one account to another
void transfer_money(bank *bank, int from_account_id, int to_account_id, double amount) {
    account *from_account = find_account_by_id(bank, from_account_id);
    account *to_account = find_account_by_id(bank, to_account_id);
    if (from_account != NULL && to_account != NULL) {
        if (from_account->balance >= amount) {
            from_account->balance -= amount;
            to_account->balance += amount;
        }
    }
}

// Print the details of a customer
void print_customer(customer *customer) {
    printf("Name: %s\n", customer->name);
    printf("Address: %s\n", customer->address);
    printf("Phone: %s\n", customer->phone);
    printf("Number of accounts: %d\n", customer->num_accounts);
    for (int i = 0; i < customer->num_accounts; i++) {
        printf("Account ID: %d\n", customer->account_ids[i]);
    }
}

// Print the details of an account
void print_account(account *account) {
    printf("ID: %d\n", account->id);
    printf("Balance: %.2f\n", account->balance);
    printf("Customer ID: %d\n", account->customer_id);
}

// Print the details of the bank
void print_bank(bank *bank) {
    printf("Number of customers: %d\n", bank->num_customers);
    for (int i = 0; i < bank->num_customers; i++) {
        print_customer(&bank->customers[i]);
    }
    printf("Number of accounts: %d\n", bank->num_accounts);
    for (int i = 0; i < bank->num_accounts; i++) {
        print_account(&bank->accounts[i]);
    }
}

int main() {
    // Create a new bank
    bank *bank = create_bank();

    // Add some customers to the bank
    customer customer1 = {"John Doe", "123 Main Street", "555-1212", 2, {1, 2}};
    add_customer(bank, customer1);
    customer customer2 = {"Jane Doe", "456 Elm Street", "555-1213", 1, {3}};
    add_customer(bank, customer2);

    // Add some accounts to the bank
    account account1 = {1, 1000.00, 1};
    add_account(bank, account1);
    account account2 = {2, 2000.00, 1};
    add_account(bank, account2);
    account account3 = {3, 3000.00, 2};
    add_account(bank, account3);

    // Print the details of the bank
    print_bank(bank);

    // Deposit money into an account
    deposit_money(bank, 1, 500.00);

    // Withdraw money from an account
    withdraw_money(bank, 2, 1000.00);

    // Transfer money from one account to another
    transfer_money(bank, 1, 3, 1000.00);

    // Print the details of the bank again
    print_bank(bank);

    return 0;
}