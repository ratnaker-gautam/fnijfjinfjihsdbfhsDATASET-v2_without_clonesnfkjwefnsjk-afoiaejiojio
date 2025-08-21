//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: immersive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 500
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

struct account {
    char name[MAX_NAME_LENGTH];
    int account_number;
    double balance;
};

struct transaction {
    int account_number;
    char type[MAX_NAME_LENGTH];
    double amount;
    char date[MAX_AMOUNT_LENGTH];
};

int num_accounts = 0;
struct account accounts[MAX_ACCOUNTS];

int num_transactions = 0;
struct transaction transactions[MAX_TRANSACTIONS];

void add_account(char *name, int account_number, double balance) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].account_number = account_number;
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void add_transaction(int account_number, char *type, double amount, char *date) {
    strcpy(transactions[num_transactions].type, type);
    transactions[num_transactions].account_number = account_number;
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].date, date);
    num_transactions++;
}

void display_accounts() {
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("Name: %s\nAccount Number: %d\nBalance: $%.2f\n\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
    }
}

void display_transactions() {
    printf("Transactions:\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("Account Number: %d\nType: %s\nAmount: $%.2f\nDate: %s\n\n", transactions[i].account_number, transactions[i].type, transactions[i].amount, transactions[i].date);
    }
}

int main() {
    add_account("John Doe", 12345, 1000.00);
    add_account("Jane Doe", 67890, 5000.00);

    add_transaction(12345, "Deposit", 2000.00, "01/01/2022");
    add_transaction(67890, "Withdrawal", 1000.00, "02/02/2022");

    display_accounts();
    display_transactions();

    return 0;
}