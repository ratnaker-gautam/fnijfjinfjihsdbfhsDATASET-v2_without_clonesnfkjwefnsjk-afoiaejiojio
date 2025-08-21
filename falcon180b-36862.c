//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: scientific
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    int account_number;
    char name[MAX_NAME_LEN];
    double balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    char description[MAX_NAME_LEN];
    double amount;
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(int account_number, char* name, double balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }
    accounts[num_accounts].account_number = account_number;
    strncpy(accounts[num_accounts].name, name, MAX_NAME_LEN);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

int find_account(int account_number) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            return i;
        }
    }
    return -1;
}

void add_transaction(int account_number_from, int account_number_to, char* description, double amount) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }
    int from_index = find_account(account_number_from);
    int to_index = find_account(account_number_to);
    if (from_index == -1 || to_index == -1) {
        printf("Error: Account not found.\n");
        return;
    }
    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    strncpy(transactions[num_transactions].description, description, MAX_NAME_LEN);
    transactions[num_transactions].amount = amount;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d - %s - %.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d -> %d - %s - %.2f\n", transactions[i].account_number_from, transactions[i].account_number_to, transactions[i].description, transactions[i].amount);
    }
}

int main() {
    add_account(12345, "John Doe", 1000.00);
    add_account(67890, "Jane Smith", 5000.00);
    add_transaction(12345, 67890, "Transfer", 200.00);
    add_transaction(67890, 12345, "Transfer", 300.00);
    print_accounts();
    print_transactions();
    return 0;
}