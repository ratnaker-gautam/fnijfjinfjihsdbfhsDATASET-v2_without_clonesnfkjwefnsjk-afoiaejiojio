//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    int account_number;
    char name[MAX_NAME_LENGTH];
    int balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    char description[MAX_NAME_LENGTH];
    int amount;
    time_t timestamp;
} Transaction;

int num_accounts = 0;
int num_transactions = 0;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];

void add_account(int account_number, char* name, int balance) {
    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(int account_number_from, int account_number_to, char* description, int amount) {
    Transaction transaction;
    transaction.account_number_from = account_number_from;
    transaction.account_number_to = account_number_to;
    strcpy(transaction.description, description);
    transaction.amount = amount;
    transaction.timestamp = time(NULL);
    transactions[num_transactions] = transaction;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d: %s ($%s)\n", accounts[i].account_number, accounts[i].name, accounts[i].balance >= 0? "" : "-");
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s %d -> %d ($%s) %s\n", accounts[transactions[i].account_number_from].name, transactions[i].account_number_from, transactions[i].account_number_to, transactions[i].amount >= 0? "" : "-", ctime(&transactions[i].timestamp));
    }
}

void main() {
    add_account(12345, "John Doe", 1000);
    add_account(67890, "Jane Smith", -500);
    add_transaction(12345, 67890, "Payment", 250);
    add_transaction(67890, 12345, "Refund", -150);
    print_accounts();
    print_transactions();
}