//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: Sherlock Holmes
#include <stdio.h>
#include <stdlib.h>

// Define the structure of a bank account
typedef struct {
    int accountNumber;
    char name[50];
    double balance;
} BankAccount;

// Define the structure of a transaction
typedef struct {
    int type;
    int accountNumber;
    double amount;
    char description[100];
    time_t timestamp;
} Transaction;

// Open the transactions log file
FILE *openTransactionsLog() {
    FILE *file = fopen("transactions.log", "a");
    if (file == NULL) {
        printf("Error: Could not open transactions log file.\n");
        exit(1);
    }
    return file;
}

// Write a transaction to the log file
void writeTransaction(FILE *file, Transaction transaction) {
    fprintf(file, "%d,%d,%.2f,%s,%s\n", transaction.type, transaction.accountNumber, transaction.amount, transaction.description, ctime(&transaction.timestamp));
}

// Close the transactions log file
void closeTransactionsLog(FILE *file) {
    fclose(file);
}

// Create a new bank account
BankAccount createAccount(int accountNumber, char *name, double initialBalance) {
    BankAccount account = {accountNumber, strncpy(name, "", 50), initialBalance};
    return account;
}

// Deposit an amount into a bank account
void deposit(BankAccount *account, double amount) {
    account->balance += amount;
}

// Withdraw an amount from a bank account
int withdraw(BankAccount *account, double amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
        return 1;
    } else {
        printf("Insufficient funds.\n");
        return 0;
    }
}

// Transfer an amount between two bank accounts
int transfer(BankAccount *fromAccount, BankAccount *toAccount, double amount) {
    if (withdraw(fromAccount, amount)) {
        deposit(toAccount, amount);
        Transaction transaction = {2, fromAccount->accountNumber, amount, "Transfer to account ", time(NULL)};
        writeTransaction(openTransactionsLog(), transaction);
        closeTransactionsLog(stdout);
        return 1;
    } else {
        return 0;
    }
}

// Main function
int main() {
    // Create two bank accounts
    BankAccount account1 = createAccount(1, "Sherlock Holmes", 1000.00);
    BankAccount account2 = createAccount(2, "Dr. John Watson", 500.00);

    // Perform some transactions
    deposit(&account1, 200.00);
    withdraw(&account1, 50.00);
    transfer(&account1, &account2, 300.00);

    // Print the final balances
    printf("Final balance of account %d: $%.2f\n", account1.accountNumber, account1.balance);
    printf("Final balance of account %d: $%.2f\n", account2.accountNumber, account2.balance);

    return 0;
}