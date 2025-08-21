//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: Ada Lovelace
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Constants
#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

// Account structure
typedef struct {
    char name[50];
    int balance;
} Account;

// Transaction structure
typedef struct {
    int account_number;
    int amount;
    char type[10];
} Transaction;

// Function to create an account
Account create_account(char *name, int balance) {
    Account account;
    strcpy(account.name, name);
    account.balance = balance;
    return account;
}

// Function to deposit money into an account
void deposit(Account *account, int amount) {
    account->balance += amount;
}

// Function to withdraw money from an account
void withdraw(Account *account, int amount) {
    if (amount <= account->balance) {
        account->balance -= amount;
    } else {
        printf("Insufficient funds.\n");
    }
}

// Function to print an account statement
void print_statement(Account account) {
    printf("Account: %s\n", account.name);
    printf("Balance: %d\n", account.balance);
}

// Main function
int main() {
    // Create an array of accounts
    Account accounts[MAX_ACCOUNTS];

    // Create an array of transactions
    Transaction transactions[MAX_TRANSACTIONS];

    // Initialize the accounts
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i] = create_account("", 0);
    }

    // Initialize the transactions
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        transactions[i].account_number = 0;
        transactions[i].amount = 0;
        strcpy(transactions[i].type, "");
    }

    // Read the transactions from a file
    FILE *file = fopen("transactions.txt", "r");
    if (file == NULL) {
        printf("Error opening file.\n");
        return 1;
    }

    char line[100];
    int line_number = 0;
    while (fgets(line, sizeof(line), file)) {
        // Parse the line
        char *account_number_string = strtok(line, ",");
        char *amount_string = strtok(NULL, ",");
        char *type = strtok(NULL, ",");

        // Convert the strings to integers
        int account_number = atoi(account_number_string);
        int amount = atoi(amount_string);

        // Create the transaction
        Transaction transaction;
        transaction.account_number = account_number;
        transaction.amount = amount;
        strcpy(transaction.type, type);

        // Add the transaction to the array
        transactions[line_number] = transaction;

        line_number++;
    }

    // Close the file
    fclose(file);

    // Process the transactions
    for (int i = 0; i < line_number; i++) {
        Transaction transaction = transactions[i];

        // Get the account
        Account *account = &accounts[transaction.account_number];

        // Process the transaction
        if (strcmp(transaction.type, "deposit") == 0) {
            deposit(account, transaction.amount);
        } else if (strcmp(transaction.type, "withdraw") == 0) {
            withdraw(account, transaction.amount);
        } else {
            printf("Invalid transaction type.\n");
        }
    }

    // Print the account statements
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        Account account = accounts[i];

        if (account.balance > 0) {
            print_statement(account);
        }
    }

    return 0;
}