//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 100

// Define the transaction struct
typedef struct {
    char category[50];
    double amount;
    char date[20];
} Transaction;

// Define the account struct
typedef struct {
    char name[50];
    double balance;
    Transaction transactions[MAX_TRANSACTIONS];
    int numTransactions;
} Account;

// Function to create a new transaction
void createTransaction(Transaction* transaction, char* category, double amount, char* date) {
    strcpy(transaction->category, category);
    transaction->amount = amount;
    strcpy(transaction->date, date);
}

// Function to add a transaction to an account
void addTransaction(Account* account, Transaction transaction) {
    account->transactions[account->numTransactions++] = transaction;
}

// Function to display all transactions for an account
void displayTransactions(Account account) {
    printf("Transactions for %s:\n", account.name);
    for (int i = 0; i < account.numTransactions; i++) {
        printf("%s - $%.2f - %s\n", account.transactions[i].category, account.transactions[i].amount, account.transactions[i].date);
    }
}

// Function to calculate the total balance for an account
double calculateBalance(Account account) {
    double balance = account.balance;
    for (int i = 0; i < account.numTransactions; i++) {
        if (account.transactions[i].amount < 0) {
            balance -= account.transactions[i].amount;
        } else {
            balance += account.transactions[i].amount;
        }
    }
    return balance;
}

int main() {
    // Create a new account
    Account myAccount;
    strcpy(myAccount.name, "My Account");
    myAccount.balance = 1000;
    myAccount.numTransactions = 0;

    // Add some transactions
    Transaction groceryTransaction;
    createTransaction(&groceryTransaction, "Groceries", -50.00, "2021-01-01");
    addTransaction(&myAccount, groceryTransaction);

    Transaction paycheckTransaction;
    createTransaction(&paycheckTransaction, "Paycheck", 2000.00, "2021-01-15");
    addTransaction(&myAccount, paycheckTransaction);

    // Display the transactions and balance
    displayTransactions(myAccount);
    printf("Current balance: $%.2f\n", calculateBalance(myAccount));

    return 0;
}