//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of customers and accounts
#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 1000

// Define the account types
enum account_type {
    SAVINGS,
    CHECKING,
    LOAN
};

// Define the customer struct
typedef struct customer {
    char name[50];
    char address[100];
    char phone[20];
    int num_accounts;
    int accounts[MAX_ACCOUNTS];
} customer_t;

// Define the account struct
typedef struct account {
    int account_number;
    enum account_type type;
    double balance;
} account_t;

// Define the bank struct
typedef struct bank {
    customer_t customers[MAX_CUSTOMERS];
    account_t accounts[MAX_ACCOUNTS];
    int num_customers;
    int num_accounts;
} bank_t;

// Create a new bank
bank_t *create_bank() {
    bank_t *bank = malloc(sizeof(bank_t));
    bank->num_customers = 0;
    bank->num_accounts = 0;
    return bank;
}

// Add a new customer to the bank
void add_customer(bank_t *bank, customer_t customer) {
    bank->customers[bank->num_customers] = customer;
    bank->num_customers++;
}

// Add a new account to the bank
void add_account(bank_t *bank, account_t account) {
    bank->accounts[bank->num_accounts] = account;
    bank->num_accounts++;
}

// Find a customer by name
customer_t *find_customer_by_name(bank_t *bank, char *name) {
    for (int i = 0; i < bank->num_customers; i++) {
        if (strcmp(bank->customers[i].name, name) == 0) {
            return &bank->customers[i];
        }
    }
    return NULL;
}

// Find an account by account number
account_t *find_account_by_number(bank_t *bank, int account_number) {
    for (int i = 0; i < bank->num_accounts; i++) {
        if (bank->accounts[i].account_number == account_number) {
            return &bank->accounts[i];
        }
    }
    return NULL;
}

// Deposit money into an account
void deposit_money(account_t *account, double amount) {
    account->balance += amount;
}

// Withdraw money from an account
void withdraw_money(account_t *account, double amount) {
    if (amount > account->balance) {
        printf("Insufficient funds\n");
    } else {
        account->balance -= amount;
    }
}

// Transfer money between accounts
void transfer_money(account_t *from_account, account_t *to_account, double amount) {
    if (amount > from_account->balance) {
        printf("Insufficient funds\n");
    } else {
        from_account->balance -= amount;
        to_account->balance += amount;
    }
}

// Print the bank's records
void print_bank_records(bank_t *bank) {
    for (int i = 0; i < bank->num_customers; i++) {
        printf("Customer: %s\n", bank->customers[i].name);
        printf("Address: %s\n", bank->customers[i].address);
        printf("Phone: %s\n", bank->customers[i].phone);
        printf("Accounts:\n");
        for (int j = 0; j < bank->customers[i].num_accounts; j++) {
            account_t *account = find_account_by_number(bank, bank->customers[i].accounts[j]);
            printf("  Account Number: %d\n", account->account_number);
            printf("  Type: %s\n", account->type == SAVINGS ? "Savings" : account->type == CHECKING ? "Checking" : "Loan");
            printf("  Balance: %.2f\n", account->balance);
        }
    }
}

// Main function
int main() {
    // Create a new bank
    bank_t *bank = create_bank();

    // Add some customers to the bank
    customer_t customer1 = {
        .name = "John Doe",
        .address = "123 Main Street",
        .phone = "555-1212",
        .num_accounts = 2,
        .accounts = {12345, 54321}
    };
    add_customer(bank, customer1);

    customer_t customer2 = {
        .name = "Jane Doe",
        .address = "456 Elm Street",
        .phone = "555-1213",
        .num_accounts = 1,
        .accounts = {67890}
    };
    add_customer(bank, customer2);

    // Add some accounts to the bank
    account_t account1 = {
        .account_number = 12345,
        .type = SAVINGS,
        .balance = 1000.00
    };
    add_account(bank, account1);

    account_t account2 = {
        .account_number = 54321,
        .type = CHECKING,
        .balance = 500.00
    };
    add_account(bank, account2);

    account_t account3 = {
        .account_number = 67890,
        .type = LOAN,
        .balance = 10000.00
    };
    add_account(bank, account3);

    // Print the bank's records
    print_bank_records(bank);

    return 0;
}