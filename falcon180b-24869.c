//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

#define MAX_ACCOUNTS 5
#define MAX_TRANSACTIONS 50

typedef struct {
    char name[50];
    double balance;
} Account;

typedef struct {
    char description[100];
    double amount;
    int isIncome;
} Transaction;

void addAccount(Account* accounts, int numAccounts, char* name, double balance) {
    for (int i = 0; i < numAccounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            accounts[i].balance += balance;
            return;
        }
    }
    strcpy(accounts[numAccounts].name, name);
    accounts[numAccounts].balance = balance;
    numAccounts++;
}

void addTransaction(Transaction* transactions, int numTransactions, char* description, double amount, int isIncome) {
    for (int i = 0; i < numTransactions; i++) {
        if (strcmp(transactions[i].description, description) == 0) {
            transactions[i].amount += amount;
            return;
        }
    }
    strcpy(transactions[numTransactions].description, description);
    transactions[numTransactions].amount = amount;
    transactions[numTransactions].isIncome = isIncome;
    numTransactions++;
}

void printAccounts(Account* accounts, int numAccounts) {
    printf("Accounts:\n");
    for (int i = 0; i < numAccounts; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }
}

void printTransactions(Transaction* transactions, int numTransactions) {
    printf("\nTransactions:\n");
    double totalIncome = 0.0;
    double totalExpense = 0.0;
    for (int i = 0; i < numTransactions; i++) {
        printf("%s: $%.2f (%s)\n", transactions[i].description, transactions[i].amount, transactions[i].isIncome? "income" : "expense");
        if (transactions[i].isIncome) {
            totalIncome += transactions[i].amount;
        } else {
            totalExpense += transactions[i].amount;
        }
    }
    printf("\nTotal Income: $%.2f\n", totalIncome);
    printf("Total Expense: $%.2f\n", totalExpense);
}

int main() {
    Account accounts[MAX_ACCOUNTS];
    int numAccounts = 0;
    addAccount(accounts, numAccounts, "Checking", 1000.00);
    addAccount(accounts, numAccounts, "Savings", 5000.00);

    Transaction transactions[MAX_TRANSACTIONS];
    int numTransactions = 0;
    addTransaction(transactions, numTransactions, "Paycheck", 2000.00, 1);
    addTransaction(transactions, numTransactions, "Groceries", -150.00, 0);
    addTransaction(transactions, numTransactions, "Rent", -1000.00, 0);

    printAccounts(accounts, numAccounts);
    printTransactions(transactions, numTransactions);

    return 0;
}