//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: real-life
#include <stdio.h>
#include <stdlib.h>

// Define the structure for a transaction
typedef struct {
    char description[100];
    double amount;
    char category[100];
} Transaction;

// Define the structure for an account
typedef struct {
    char name[100];
    double balance;
} Account;

// Function to add a transaction to an account
void addTransaction(Transaction* transaction, Account* account) {
    account->balance += transaction->amount;
    printf("Transaction added: %s - $%.2f\n", transaction->description, transaction->amount);
}

// Function to display all transactions for an account
void displayTransactions(Transaction transactions[], int numTransactions, Account account) {
    printf("Transactions for %s:\n", account.name);
    for (int i = 0; i < numTransactions; i++) {
        printf("%s - $%.2f (%s)\n", transactions[i].description, transactions[i].amount, transactions[i].category);
    }
}

// Function to create a new account
Account createAccount(char* name, double initialBalance) {
    Account account;
    strcpy(account.name, name);
    account.balance = initialBalance;
    return account;
}

// Function to create a new transaction
Transaction createTransaction(char* description, double amount, char* category) {
    Transaction transaction;
    strcpy(transaction.description, description);
    transaction.amount = amount;
    strcpy(transaction.category, category);
    return transaction;
}

// Main function
int main() {
    // Create a new account
    Account checkingAccount = createAccount("Checking", 1000.00);

    // Add some transactions
    Transaction transactions[3];
    transactions[0] = createTransaction("Groceries", 50.00, "Food");
    transactions[1] = createTransaction("Gas", 25.00, "Transportation");
    transactions[2] = createTransaction("Rent", 800.00, "Housing");

    // Add the transactions to the account
    for (int i = 0; i < 3; i++) {
        addTransaction(&transactions[i], &checkingAccount);
    }

    // Display the transactions for the account
    displayTransactions(transactions, 3, checkingAccount);

    return 0;
}