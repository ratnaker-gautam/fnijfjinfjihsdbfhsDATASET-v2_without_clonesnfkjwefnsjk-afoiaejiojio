//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: safe
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 100

typedef struct {
    int account_number;
    char name[50];
    float balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    float amount;
    char description[100];
} Transaction;

Account accounts[MAX_ACCOUNTS];
Transaction transactions[MAX_TRANSACTIONS];
int num_accounts = 0;
int num_transactions = 0;

void add_account(int account_number, char* name, float balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }
    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(int account_number_from, int account_number_to, float amount, char* description) {
    if (num_transactions >= MAX_TRANSACTIONS) {
        printf("Error: Maximum number of transactions reached.\n");
        return;
    }
    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].description, description);
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d: %s - $%.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%d: $%.2f transferred from %d to %d - %s\n", i+1, transactions[i].amount, transactions[i].account_number_from, transactions[i].account_number_to, transactions[i].description);
    }
}

int main() {
    add_account(12345, "John Doe", 1000.00);
    add_account(67890, "Jane Smith", 5000.00);
    add_transaction(12345, 67890, 200.00, "Payment for services");
    add_transaction(67890, 12345, 1500.00, "Loan repayment");
    print_accounts();
    print_transactions();
    return 0;
}