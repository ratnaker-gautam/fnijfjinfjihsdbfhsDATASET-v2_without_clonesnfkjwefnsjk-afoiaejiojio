//MISTRAL-7B DATASET v1.0 Category: Personal Finance Planner ; Style: excited
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

typedef struct {
    char name[50];
    float amount;
    struct Transaction* next;
} Transaction;

typedef struct {
    char accountName[50];
    float balance;
    Transaction* transactions;
} Account;

void initAccount(Account* account) {
    strcpy(account->accountName, "");
    account->balance = 0.0;
    account->transactions = NULL;
}

Transaction* createTransaction(char* name, float amount) {
    Transaction* newTransaction = (Transaction*)malloc(sizeof(Transaction));
    strcpy(newTransaction->name, name);
    newTransaction->amount = amount;
    newTransaction->next = NULL;
    return newTransaction;
}

void addTransaction(Account* account, char* name, float amount) {
    Transaction* newTransaction = createTransaction(name, amount);
    newTransaction->next = account->transactions;
    account->transactions = newTransaction;
    account->balance += amount;
}

void displayTransactions(Account* account) {
    Transaction* currentTransaction = account->transactions;
    printf("\nTransactions for %s:\n", account->accountName);
    while (currentTransaction != NULL) {
        printf("\n%s: %.2f", currentTransaction->name, currentTransaction->amount);
        currentTransaction = currentTransaction->next;
    }
    printf("\nTotal balance: %.2f\n", account->balance);
}

int main() {
    Account myAccount;
    initAccount(&myAccount);
    strcpy(myAccount.accountName, "Exciting Personal Finance Planner");

    addTransaction(&myAccount, "Groceries", 50.32);
    addTransaction(&myAccount, "Gasoline", 35.17);
    addTransaction(&myAccount, "Salary", 2000.00);

    displayTransactions(&myAccount);

    return 0;
}