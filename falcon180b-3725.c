//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: statistical
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_NAME_LENGTH 50
#define MAX_TRANSACTION_LENGTH 100

typedef struct {
    int account_number;
    char name[MAX_NAME_LENGTH];
    double balance;
} Account;

int account_count = 0;
Account accounts[MAX_ACCOUNTS];

void create_account(int account_number, char* name, double initial_balance) {
    if (account_count >= MAX_ACCOUNTS) {
        printf("Cannot create account: maximum number of accounts reached.\n");
        return;
    }

    strcpy(accounts[account_count].name, name);
    accounts[account_count].account_number = account_number;
    accounts[account_count].balance = initial_balance;

    account_count++;
}

void deposit(int account_number, double amount) {
    for (int i = 0; i < account_count; i++) {
        if (accounts[i].account_number == account_number) {
            accounts[i].balance += amount;
            printf("Deposit of $%.2f made to account %d.\n", amount, account_number);
            return;
        }
    }

    printf("Account not found.\n");
}

void withdraw(int account_number, double amount) {
    for (int i = 0; i < account_count; i++) {
        if (accounts[i].account_number == account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrawal of $%.2f made from account %d.\n", amount, account_number);
                return;
            } else {
                printf("Insufficient funds.\n");
            }
        }
    }

    printf("Account not found.\n");
}

void print_accounts() {
    printf("Account Number\tName\t\tBalance\n");
    for (int i = 0; i < account_count; i++) {
        printf("%d\t%s\t\t$%.2f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

int main() {
    create_account(12345, "John Doe", 1000.00);
    create_account(67890, "Jane Smith", 500.00);

    deposit(12345, 200.00);
    withdraw(67890, 100.00);

    print_accounts();

    return 0;
}