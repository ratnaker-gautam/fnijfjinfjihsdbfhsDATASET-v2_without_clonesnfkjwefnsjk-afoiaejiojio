//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: optimized
#include <stdio.h>
#include <stdlib.h>

// Define the maximum number of transactions
#define MAX_TRANSACTIONS 1000

// Define the structure for a transaction
typedef struct {
    char description[100];
    double amount;
    char category[50];
    int date;
} Transaction;

// Define the structure for an account
typedef struct {
    char name[50];
    double balance;
    Transaction transactions[MAX_TRANSACTIONS];
    int numTransactions;
} Account;

// Function to add a transaction to an account
void addTransaction(Account* account, Transaction transaction) {
    account->transactions[account->numTransactions] = transaction;
    account->numTransactions++;
}

// Function to print a transaction
void printTransaction(Transaction transaction) {
    printf("Description: %s\n", transaction.description);
    printf("Amount: $%.2f\n", transaction.amount);
    printf("Category: %s\n", transaction.category);
    printf("Date: %d\n\n", transaction.date);
}

// Function to print an account
void printAccount(Account account) {
    printf("Account Name: %s\n", account.name);
    printf("Account Balance: $%.2f\n\n", account.balance);
    printf("Transactions:\n");
    for (int i=0; i<account.numTransactions; i++) {
        printTransaction(account.transactions[i]);
    }
}

// Function to sort transactions by date
void sortTransactions(Transaction transactions[], int numTransactions) {
    for (int i=0; i<numTransactions-1; i++) {
        for (int j=i+1; j<numTransactions; j++) {
            if (transactions[i].date > transactions[j].date) {
                Transaction temp = transactions[i];
                transactions[i] = transactions[j];
                transactions[j] = temp;
            }
        }
    }
}

// Function to calculate the total balance of an account
double calculateTotalBalance(Account account) {
    double totalBalance = account.balance;
    for (int i=0; i<account.numTransactions; i++) {
        totalBalance += account.transactions[i].amount;
    }
    return totalBalance;
}

int main() {
    // Create an account
    Account myAccount;
    strcpy(myAccount.name, "My Account");
    myAccount.balance = 1000.00;
    myAccount.numTransactions = 0;

    // Add some transactions
    Transaction transaction1;
    strcpy(transaction1.description, "Salary");
    transaction1.amount = 500.00;
    transaction1.category[0] = '\0';
    transaction1.date = 1;
    addTransaction(&myAccount, transaction1);

    Transaction transaction2;
    strcpy(transaction2.description, "Groceries");
    transaction2.amount = -150.00;
    transaction2.category[0] = '\0';
    transaction2.date = 3;
    addTransaction(&myAccount, transaction2);

    // Print the account
    printAccount(myAccount);

    // Sort the transactions by date
    sortTransactions(myAccount.transactions, myAccount.numTransactions);

    // Print the account again
    printAccount(myAccount);

    // Calculate the total balance of the account
    double totalBalance = calculateTotalBalance(myAccount);
    printf("Total Balance: $%.2f\n", totalBalance);

    return 0;
}