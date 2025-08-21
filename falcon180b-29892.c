//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: recursive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct {
    char name[50];
    int account_number;
    float balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    float amount;
    char description[100];
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void create_account(char* name, int account_number, float balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].account_number = account_number;
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

int find_account_number(char* name) {
    int i;
    for (i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return accounts[i].account_number;
        }
    }
    return -1;
}

void create_transaction(int account_number_from, int account_number_to, float amount, char* description) {
    strcpy(transactions[num_transactions].description, description);
    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    transactions[num_transactions].amount = amount;
    num_transactions++;
}

void print_accounts() {
    printf("Accounts:\n");
    printf("Name\tAccount Number\tBalance\n");
    int i;
    for (i = 0; i < num_accounts; i++) {
        printf("%s\t%d\t%.2f\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    printf("Description\tFrom Account\tTo Account\tAmount\n");
    int i;
    for (i = 0; i < num_transactions; i++) {
        printf("%s\t%d\t%d\t%.2f\n", transactions[i].description, transactions[i].account_number_from, transactions[i].account_number_to, transactions[i].amount);
    }
}

void main() {
    create_account("John Doe", 1, 1000.00);
    create_account("Jane Smith", 2, 500.00);
    create_transaction(1, 2, 200.00, "Transfer to Jane Smith");
    print_accounts();
    print_transactions();
}