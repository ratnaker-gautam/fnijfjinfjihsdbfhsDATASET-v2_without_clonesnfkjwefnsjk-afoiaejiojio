//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: artistic
#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <ctype.h>

#define MAX_ACCOUNTS 1000
#define MAX_NAME 50
#define MAX_AMOUNT 1000000

typedef struct account {
    char name[MAX_NAME];
    int account_number;
    double balance;
} Account;

int num_accounts = 0;
Account accounts[MAX_ACCOUNTS];

void add_account(char *name, int account_number, double balance) {
    num_accounts++;
    strcpy(accounts[num_accounts - 1].name, name);
    accounts[num_accounts - 1].account_number = account_number;
    accounts[num_accounts - 1].balance = balance;
}

int find_account(char *name) {
    int i;
    for (i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].name, name) == 0) {
            return i;
        }
    }
    return -1;
}

void deposit(char *name, double amount) {
    int account_number = find_account(name);
    if (account_number!= -1) {
        accounts[account_number].balance += amount;
        printf("%s deposited $%.2f into account #%d.\n", name, amount, accounts[account_number].account_number);
    } else {
        printf("Account not found.\n");
    }
}

void withdraw(char *name, double amount) {
    int account_number = find_account(name);
    if (account_number!= -1) {
        if (accounts[account_number].balance >= amount) {
            accounts[account_number].balance -= amount;
            printf("%s withdrew $%.2f from account #%d.\n", name, amount, accounts[account_number].account_number);
        } else {
            printf("Insufficient funds.\n");
        }
    } else {
        printf("Account not found.\n");
    }
}

void check_balance(char *name) {
    int account_number = find_account(name);
    if (account_number!= -1) {
        printf("The balance of account #%d is $%.2f.\n", accounts[account_number].account_number, accounts[account_number].balance);
    } else {
        printf("Account not found.\n");
    }
}

int main() {
    add_account("John Doe", 123456, 1000.00);
    add_account("Jane Smith", 789012, 500.00);

    deposit("John Doe", 500.00);
    withdraw("John Doe", 200.00);
    check_balance("John Doe");
    check_balance("Jane Smith");

    return 0;
}