//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNT_NUMBER_LENGTH 10
#define MAX_ACCOUNT_HOLDER_NAME_LENGTH 30
#define MAX_TRANSACTION_TYPE_LENGTH 10
#define MAX_AMOUNT_LENGTH 10
#define MAX_DATE_LENGTH 10

typedef struct {
    char accountNumber[MAX_ACCOUNT_NUMBER_LENGTH];
    char accountHolderName[MAX_ACCOUNT_HOLDER_NAME_LENGTH];
    char transactionType[MAX_TRANSACTION_TYPE_LENGTH];
    char amount[MAX_AMOUNT_LENGTH];
    char date[MAX_DATE_LENGTH];
} Transaction;

typedef struct {
    Transaction transactions[100];
    int numTransactions;
} Account;

void createAccount(Account* account) {
    account->numTransactions = 0;
}

void deposit(Account* account, char* transactionType, char* amount, char* date) {
    Transaction transaction;
    strcpy(transaction.transactionType, transactionType);
    strcpy(transaction.amount, amount);
    strcpy(transaction.date, date);
    account->transactions[account->numTransactions++] = transaction;
}

void withdraw(Account* account, char* transactionType, char* amount, char* date) {
    Transaction transaction;
    strcpy(transaction.transactionType, transactionType);
    strcpy(transaction.amount, amount);
    strcpy(transaction.date, date);
    account->transactions[account->numTransactions++] = transaction;
}

void printAccount(Account* account) {
    printf("Account Number: %s\n", account->transactions[0].accountNumber);
    printf("Account Holder Name: %s\n", account->transactions[0].accountHolderName);
    printf("Transaction Type\tAmount\t\tDate\n");
    for (int i = 0; i < account->numTransactions; i++) {
        printf("%s\t\t%s\t\t%s\n", account->transactions[i].transactionType,
               account->transactions[i].amount, account->transactions[i].date);
    }
}

int main() {
    Account account;
    createAccount(&account);

    deposit(&account, "Deposit", "1000.00", "2022-01-01");
    deposit(&account, "Deposit", "500.00", "2022-02-01");
    withdraw(&account, "Withdraw", "200.00", "2022-02-05");

    printAccount(&account);

    return 0;
}