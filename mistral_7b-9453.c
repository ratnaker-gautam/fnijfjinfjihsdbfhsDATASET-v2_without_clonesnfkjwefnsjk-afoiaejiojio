//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: futuristic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_TRANSACTIONS 100

typedef struct Transaction {
    time_t timestamp;
    char description[100];
    float amount;
} Transaction;

typedef struct Account {
    char name[50];
    float balance;
    Transaction transactions[MAX_TRANSACTIONS];
    int numTransactions;
} Account;

void initBank(Account *account, char *name) {
    strcpy(account->name, name);
    account->balance = 0.0;
    account->numTransactions = 0;
}

void deposit(Account *account, float amount, char *description) {
    if (account->numTransactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }

    account->balance += amount;

    time_t now = time(NULL);
    Transaction newTransaction = {now, description, amount};
    account->transactions[account->numTransactions++] = newTransaction;
}

void withdraw(Account *account, float amount, char *description) {
    if (account->balance < amount) {
        printf("Error: Insufficient balance.\n");
        return;
    }

    account->balance -= amount;

    time_t now = time(NULL);
    Transaction newTransaction = {now, description, -amount};
    account->transactions[account->numTransactions++] = newTransaction;
}

void checkBalance(Account *account) {
    printf("Account name: %s\n", account->name);
    printf("Current balance: %.2f\n", account->balance);
}

void printTransactions(Account *account) {
    printf("Transactions for account %s:\n", account->name);
    for (int i = 0; i < account->numTransactions; i++) {
        time_t transactionTime = account->transactions[i].timestamp;
        char* timeString = ctime(&transactionTime);

        printf("%s %s: %.2f\n", timeString, account->transactions[i].description, account->transactions[i].amount);
    }
}

int main() {
    Account myAccount;
    initBank(&myAccount, "John Doe");

    deposit(&myAccount, 1000.0, "Initial deposit");
    deposit(&myAccount, 500.0, "Paying bills");
    withdraw(&myAccount, 200.0, "Buying groceries");

    checkBalance(&myAccount);
    printTransactions(&myAccount);

    return 0;
}