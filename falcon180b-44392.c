//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_NAME 50
#define MAX_TRANSACTIONS 500

typedef struct {
    char name[MAX_NAME];
    int account_number;
    float balance;
} Account;

typedef struct {
    int account_number_from;
    int account_number_to;
    float amount;
    char description[MAX_TRANSACTIONS];
} Transaction;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];
int num_transactions = 0;
Transaction transactions[MAX_TRANSACTIONS];

void add_account(char *name, int account_number) {
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].account_number = account_number;
    accounts[num_accounts].balance = 0;
    num_accounts++;
}

void add_transaction(int account_number_from, int account_number_to, float amount, char *description) {
    transactions[num_transactions].account_number_from = account_number_from;
    transactions[num_transactions].account_number_to = account_number_to;
    transactions[num_transactions].amount = amount;
    strcpy(transactions[num_transactions].description, description);
    num_transactions++;
}

void display_accounts() {
    printf("Account Name\tAccount Number\tBalance\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("%s\t%d\t%.2f\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
    }
}

void display_transactions() {
    printf("Transaction Details\n");
    for (int i = 0; i < num_transactions; i++) {
        printf("From %d to %d, Amount: %.2f, Description: %s\n", transactions[i].account_number_from, transactions[i].account_number_to, transactions[i].amount, transactions[i].description);
    }
}

int main() {
    add_account("John Doe", 123456);
    add_account("Jane Smith", 789012);
    add_transaction(123456, 789012, 1000, "Salary");
    add_transaction(789012, 123456, 500, "Rent");
    display_accounts();
    display_transactions();
    return 0;
}