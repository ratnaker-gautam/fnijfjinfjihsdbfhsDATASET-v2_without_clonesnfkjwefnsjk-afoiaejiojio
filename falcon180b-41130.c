//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: paranoid
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_TRANSACTIONS 10000
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 20

typedef struct {
    char name[MAX_NAME_LEN];
    int account_number;
    float balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    char description[MAX_NAME_LEN];
    float amount;
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

void add_account(char* name, int account_number, float balance) {
    strncpy(accounts[num_accounts].name, name, MAX_NAME_LEN);
    accounts[num_accounts].account_number = account_number;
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

void add_transaction(int account_number_from, int account_number_to, char* description, float amount) {
    int from_index = find_account(account_number_from);
    int to_index = find_account(account_number_to);

    if (from_index == -1 || to_index == -1) {
        printf("Invalid account number(s).\n");
        return;
    }

    strncpy(transactions[num_transactions].description, description, MAX_NAME_LEN);
    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    transactions[num_transactions].amount = amount;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d. %s (%d) - Balance: $%.2f\n", i+1, accounts[i].name, accounts[i].account_number, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d. %s transferred $%.2f from account %d to account %d.\n", i+1, transactions[i].description, transactions[i].amount, transactions[i].account_number_from, transactions[i].account_number_to);
    }
}

int main() {
    // Add accounts
    add_account("John Doe", 12345, 1000.00);
    add_account("Jane Doe", 67890, 5000.00);

    // Add transactions
    add_transaction(12345, 67890, "Salary", 3000.00);
    add_transaction(67890, 12345, "Rent", 1500.00);

    // Print accounts and transactions
    print_accounts();
    print_transactions();

    return 0;
}