//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: funny
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_TRANSACTIONS 10000

typedef struct account {
    char name[50];
    int account_number;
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

void add_account(char *name, int account_number, float balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].account_number = account_number;
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(int account_number, char *type, float amount, char *date) {
    strcpy(transactions[num_transactions].type, type);
    transactions[num_transactions].account_number = account_number;
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].date, date);
    num_transactions++;
}

void print_accounts() {
    printf("Name\tAccount Number\tBalance\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s\t%d\t%.2f\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
    }
}

void print_transactions() {
    printf("Type\tAccount Number\tAmount\tDate\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("%s\t%d\t%.2f\t%s\n", transactions[i].type, transactions[i].account_number, transactions[i].amount, transactions[i].date);
    }
}

int main() {
    add_account("John Doe", 12345, 1000.00);
    add_account("Jane Doe", 67890, 500.00);

    add_transaction(12345, "Deposit", 200.00, "2021-01-01");
    add_transaction(67890, "Withdrawal", 50.00, "2021-01-02");

    print_accounts();
    print_transactions();

    return 0;
}