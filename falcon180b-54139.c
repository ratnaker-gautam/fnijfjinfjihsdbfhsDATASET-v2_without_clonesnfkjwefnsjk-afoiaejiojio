//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_TRANSACTIONS 1000
#define MAX_NAME 50

struct account {
    char name[MAX_NAME];
    int account_number;
    double balance;
};

struct transaction {
    char description[MAX_NAME];
    double amount;
    char account_name[MAX_NAME];
};

int account_count = 0;
struct account accounts[MAX_ACCOUNTS];

int transaction_count = 0;
struct transaction transactions[MAX_TRANSACTIONS];

void create_account(char* name, int account_number) {
    strcpy(accounts[account_count].name, name);
    accounts[account_count].account_number = account_number;
    accounts[account_count].balance = 0.0;
    account_count++;
}

int find_account(char* name) {
    int i;
    for (i = 0; i < account_count; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void deposit(int account_index, double amount) {
    accounts[account_index].balance += amount;
}

void withdraw(int account_index, double amount) {
    accounts[account_index].balance -= amount;
}

void create_transaction(char* description, double amount, char* account_name) {
    strcpy(transactions[transaction_count].description, description);
    transactions[transaction_count].amount = amount;
    strcpy(transactions[transaction_count].account_name, account_name);
    transaction_count++;
}

void print_accounts() {
    printf("Accounts:\n");
    printf("Name\tAccount Number\tBalance\n");
    int i;
    for (i = 0; i < account_count; i++) {
        printf("%s\t%d\t%.2f\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
    }
}

void print_transactions() {
    printf("\nTransactions:\n");
    printf("Description\tAmount\tAccount Name\n");
    int i;
    for (i = 0; i < transaction_count; i++) {
        printf("%s\t%.2f\t%s\n", transactions[i].description, transactions[i].amount, transactions[i].account_name);
    }
}

int main() {
    create_account("John Doe", 123456);
    create_account("Jane Doe", 789012);

    deposit(0, 1000.00);
    withdraw(1, 500.00);

    create_transaction("Deposit", 1000.00, "John Doe");
    create_transaction("Withdrawal", 500.00, "Jane Doe");

    print_accounts();
    print_transactions();

    return 0;
}