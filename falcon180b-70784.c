//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: creative
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 1000

// Define the transaction structure
typedef struct {
    char category[50];
    double amount;
    char date[20];
} Transaction;

// Define the account structure
typedef struct {
    char name[50];
    double balance;
    Transaction transactions[MAX_TRANSACTIONS];
    int numTransactions;
} Account;

// Function to add a transaction to an account
void addTransaction(Account* account, char* category, double amount, char* date) {
    // Check if there is space for a new transaction
    if (account->numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: Account is full.\n");
        return;
    }

    // Add the new transaction
    strcpy(account->transactions[account->numTransactions].category, category);
    account->transactions[account->numTransactions].amount = amount;
    strcpy(account->transactions[account->numTransactions].date, date);
    account->numTransactions++;
}

// Function to display an account's transactions
void displayTransactions(Account* account) {
    printf("Transactions for %s:\n", account->name);
    for (int i = 0; i < account->numTransactions; i++) {
        printf("%s - $%.2f - %s\n", account->transactions[i].category, account->transactions[i].amount, account->transactions[i].date);
    }
}

// Function to calculate an account's balance
double calculateBalance(Account* account) {
    double balance = account->balance;
    for (int i = 0; i < account->numTransactions; i++) {
        if (account->transactions[i].category[0] == 'D') {
            balance -= account->transactions[i].amount;
        } else if (account->transactions[i].category[0] == 'C') {
            balance += account->transactions[i].amount;
        }
    }
    return balance;
}

int main() {
    // Create an account
    Account myAccount;
    strcpy(myAccount.name, "My Account");
    myAccount.balance = 1000.00;
    myAccount.numTransactions = 0;

    // Add some transactions
    addTransaction(&myAccount, "Salary", 2000.00, "2022-01-01");
    addTransaction(&myAccount, "Rent", -1000.00, "2022-01-15");
    addTransaction(&myAccount, "Groceries", -200.00, "2022-01-20");

    // Display the account's transactions
    displayTransactions(&myAccount);

    // Calculate the account's balance
    double balance = calculateBalance(&myAccount);
    printf("Current balance: $%.2f\n", balance);

    return 0;
}