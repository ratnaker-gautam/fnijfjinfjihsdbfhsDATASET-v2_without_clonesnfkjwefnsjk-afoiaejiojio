//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of customers
#define MAX_CUSTOMERS 1000

// Define the structure for a customer
typedef struct {
    char name[50];
    int accountNumber;
    float balance;
} Customer;

// Define the structure for a transaction
typedef struct {
    int type;
    int accountNumber;
    float amount;
    char description[100];
} Transaction;

// Define the structure for a bank
typedef struct {
    Customer customers[MAX_CUSTOMERS];
    Transaction transactions[MAX_CUSTOMERS];
} Bank;

// Function to initialize a customer
void initializeCustomer(Customer* customer) {
    strcpy(customer->name, "Unknown");
    customer->accountNumber = -1;
    customer->balance = 0.0;
}

// Function to initialize a transaction
void initializeTransaction(Transaction* transaction) {
    transaction->type = -1;
    transaction->accountNumber = -1;
    transaction->amount = 0.0;
    strcpy(transaction->description, "Unknown");
}

// Function to create a new customer
void createCustomer(Bank* bank, Customer* customer) {
    int i;

    // Find an empty slot
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (bank->customers[i].accountNumber == -1) {
            break;
        }
    }

    // Initialize the customer
    initializeCustomer(customer);
    customer->accountNumber = i + 1;
    strcpy(customer->name, "New Customer");

    // Add the customer to the bank
    bank->customers[i] = *customer;
}

// Function to create a new transaction
void createTransaction(Bank* bank, Transaction* transaction) {
    int i;

    // Find an empty slot
    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (bank->transactions[i].accountNumber == -1) {
            break;
        }
    }

    // Initialize the transaction
    initializeTransaction(transaction);
    transaction->accountNumber = i + 1;

    // Add the transaction to the bank
    bank->transactions[i] = *transaction;
}

// Function to display all customers
void displayCustomers(Bank* bank) {
    int i;

    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (bank->customers[i].accountNumber!= -1) {
            printf("Customer %d: %s\n", bank->customers[i].accountNumber, bank->customers[i].name);
        }
    }
}

// Function to display all transactions
void displayTransactions(Bank* bank) {
    int i;

    for (i = 0; i < MAX_CUSTOMERS; i++) {
        if (bank->transactions[i].accountNumber!= -1) {
            printf("Transaction %d: %s\n", bank->transactions[i].accountNumber, bank->transactions[i].description);
        }
    }
}

int main() {
    Bank bank;

    // Initialize the bank
    memset(&bank, 0, sizeof(bank));

    // Create a new customer
    Customer newCustomer;
    createCustomer(&bank, &newCustomer);

    // Create a new transaction
    Transaction newTransaction;
    createTransaction(&bank, &newTransaction);

    // Display all customers
    printf("Customers:\n");
    displayCustomers(&bank);

    // Display all transactions
    printf("\nTransactions:\n");
    displayTransactions(&bank);

    return 0;
}