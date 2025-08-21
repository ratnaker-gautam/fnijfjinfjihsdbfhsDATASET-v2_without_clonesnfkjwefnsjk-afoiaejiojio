//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: Romeo and Juliet
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 20

typedef struct {
    int account_number;
    char name[MAX_NAME_LENGTH];
    double balance;
} Account;

int account_count = 0;
Account accounts[MAX_ACCOUNTS];

void create_account(char *name) {
    if (account_count >= MAX_ACCOUNTS) {
        printf("Sorry, we have reached our maximum number of accounts.\n");
        return;
    }

    int account_number = account_count + 1;
    strcpy(accounts[account_count].name, name);
    accounts[account_count].balance = 0.0;
    accounts[account_count].account_number = account_number;

    account_count++;

    printf("Account created successfully with account number: %d\n", account_number);
}

void deposit(int account_number, double amount) {
    int i;
    for (i = 0; i < account_count; i++) {
        if (accounts[i].account_number == account_number) {
            accounts[i].balance += amount;
            printf("Deposit successful! New balance: $%.2f\n", accounts[i].balance);
            return;
        }
    }

    printf("Account not found.\n");
}

void withdraw(int account_number, double amount) {
    int i;
    for (i = 0; i < account_count; i++) {
        if (accounts[i].account_number == account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrawal successful! New balance: $%.2f\n", accounts[i].balance);
                return;
            } else {
                printf("Insufficient funds.\n");
            }
        }
    }

    printf("Account not found.\n");
}

void check_balance(int account_number) {
    int i;
    for (i = 0; i < account_count; i++) {
        if (accounts[i].account_number == account_number) {
            printf("Account Balance: $%.2f\n", accounts[i].balance);
            return;
        }
    }

    printf("Account not found.\n");
}

int main() {
    // Romeo and Juliet open a joint account
    create_account("Romeo and Juliet");

    // They deposit $1000 into their account
    deposit(1, 1000.00);

    // They check their balance
    check_balance(1);

    // They withdraw $500 for a romantic dinner
    withdraw(1, 500.00);

    // They check their balance again
    check_balance(1);

    return 0;
}