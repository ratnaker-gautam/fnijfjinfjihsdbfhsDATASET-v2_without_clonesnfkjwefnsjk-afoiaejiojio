//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: rigorous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000

typedef struct account {
    int account_number;
    char name[50];
    float balance;
} Account;

typedef struct transaction {
    int account_number;
    char type[10];
    float amount;
    char date[20];
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(int account_number, char* name, float balance) {
    accounts[num_accounts].account_number = account_number;
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(int account_number, char* type, float amount, char* date) {
    transactions[num_transactions].account_number = account_number;
    strcpy(transactions[num_transactions].type, type);
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].date, date);
    num_transactions++;
}

void print_accounts() {
    printf("Account Number | Name | Balance\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%d | %s | %.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

void print_transactions(int account_number) {
    printf("Transaction Type | Amount | Date\n");
    for (int i = 0; i < num_transactions; i++) {
        if (transactions[i].account_number == account_number) {
            printf("%s | %.2f | %s\n", transactions[i].type, transactions[i].amount, transactions[i].date);
        }
    }
}

int main() {
    add_account(12345, "John Doe", 1000.00);
    add_account(67890, "Jane Doe", 5000.00);

    add_transaction(12345, "Deposit", 2000.00, "2022-01-01");
    add_transaction(12345, "Withdrawal", 500.00, "2022-01-05");
    add_transaction(67890, "Deposit", 1000.00, "2022-01-10");

    print_accounts();

    int account_number = 12345;
    print_transactions(account_number);

    return 0;
}