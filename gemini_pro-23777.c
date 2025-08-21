//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of customers and accounts
#define MAX_CUSTOMERS 100
#define MAX_ACCOUNTS 10

// Define the account types
#define SAVINGS_ACCOUNT 1
#define CHECKING_ACCOUNT 2

// Define the customer structure
typedef struct customer {
    char name[50];
    char address[100];
    char phone[20];
    int num_accounts;
    int accounts[MAX_ACCOUNTS];
} customer;

// Define the account structure
typedef struct account {
    int account_number;
    int balance;
    int account_type;
} account;

// Create an array of customers
customer customers[MAX_CUSTOMERS];

// Create an array of accounts
account accounts[MAX_ACCOUNTS];

// Initialize the customer array
void initialize_customers() {
    for (int i = 0; i < MAX_CUSTOMERS; i++) {
        customers[i].num_accounts = 0;
    }
}

// Initialize the account array
void initialize_accounts() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].balance = 0;
    }
}

// Add a new customer
void add_customer(char *name, char *address, char *phone) {
    // Find an empty slot in the customer array
    int i;
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (customers[i].num_accounts == 0) {
            break;
        }
    }

    // If there are no empty slots, return an error
    if (i == MAX_CUSTOMERS) {
        printf("Error: No more customers can be added.\n");
        return;
    }

    // Copy the customer information into the array
    strcpy(customers[i].name, name);
    strcpy(customers[i].address, address);
    strcpy(customers[i].phone, phone);
}

// Add a new account to a customer
void add_account(int customer_index, int account_number, int account_type, int balance) {
    // Find the customer in the customer array
    customer *customer = &customers[customer_index];

    // If the customer has too many accounts, return an error
    if (customer->num_accounts == MAX_ACCOUNTS) {
        printf("Error: Customer has too many accounts.\n");
        return;
    }

    // Copy the account information into the array
    customer->accounts[customer->num_accounts] = account_number;
    customer->num_accounts++;

    // Find the account in the account array
    account *account = &accounts[account_number];

    // Copy the account information into the array
    account->balance = balance;
    account->account_type = account_type;
}

// Deposit money into an account
void deposit(int account_number, int amount) {
    // Find the account in the account array
    account *account = &accounts[account_number];

    // Add the amount to the balance
    account->balance += amount;
}

// Withdraw money from an account
void withdraw(int account_number, int amount) {
    // Find the account in the account array
    account *account = &accounts[account_number];

    // Subtract the amount from the balance
    account->balance -= amount;
}

// Print the customer information
void print_customer(int customer_index) {
    // Find the customer in the customer array
    customer *customer = &customers[customer_index];

    // Print the customer information
    printf("Customer Name: %s\n", customer->name);
    printf("Customer Address: %s\n", customer->address);
    printf("Customer Phone: %s\n", customer->phone);
    printf("Customer Accounts:\n");

    // Print the account information
    for (int i = 0; i < customer->num_accounts; i++) {
        account *account = &accounts[customer->accounts[i]];
        printf("    Account Number: %d\n", account->account_number);
        printf("    Account Balance: %d\n", account->balance);
        printf("    Account Type: ");
        if (account->account_type == SAVINGS_ACCOUNT) {
            printf("Savings Account\n");
        } else if (account->account_type == CHECKING_ACCOUNT) {
            printf("Checking Account\n");
        } else {
            printf("Unknown Account Type\n");
        }
    }
}

// Print the account information
void print_account(int account_number) {
    // Find the account in the account array
    account *account = &accounts[account_number];

    // Print the account information
    printf("Account Number: %d\n", account->account_number);
    printf("Account Balance: %d\n", account->balance);
    printf("Account Type: ");
    if (account->account_type == SAVINGS_ACCOUNT) {
        printf("Savings Account\n");
    } else if (account->account_type == CHECKING_ACCOUNT) {
        printf("Checking Account\n");
    } else {
        printf("Unknown Account Type\n");
    }
}

// Main function
int main() {
    // Initialize the customer and account arrays
    initialize_customers();
    initialize_accounts();

    // Add some customers and accounts
    add_customer("John Doe", "123 Main Street", "555-1212");
    add_account(0, 123456, SAVINGS_ACCOUNT, 1000);
    add_account(0, 654321, CHECKING_ACCOUNT, 500);
    add_customer("Jane Doe", "456 Elm Street", "555-1213");
    add_account(1, 789012, SAVINGS_ACCOUNT, 2000);
    add_account(1, 345678, CHECKING_ACCOUNT, 1000);

    // Print the customer information
    print_customer(0);
    printf("\n");
    print_customer(1);
    printf("\n");

    // Print the account information
    print_account(123456);
    printf("\n");
    print_account(654321);
    printf("\n");

    // Deposit money into an account
    deposit(123456, 100);

    // Withdraw money from an account
    withdraw(654321, 50);

    // Print the updated account information
    print_account(123456);
    printf("\n");
    print_account(654321);

    return 0;
}