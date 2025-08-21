//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: configurable
#include <stdio.h>
#include <stdlib.h>

#define MAX_ACCOUNTS 100

typedef struct {
    int account_number;
    char *name;
    double balance;
} account;

account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void add_account(int account_number, char *name, double balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    accounts[num_accounts].account_number = account_number;
    accounts[num_accounts].name = name;
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void print_accounts() {
    for (int i = 0; i < num_accounts; i++) {
        printf("Account %d: %s, %f\n", accounts[i].account_number, accounts[i].name, accounts[i].balance);
    }
}

void deposit(int account_number, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            accounts[i].balance += amount;
            printf("Deposited %f into account %d.\n", amount, account_number);
            return;
        }
    }

    printf("Error: Account not found.\n");
}

void withdraw(int account_number, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrew %f from account %d.\n", amount, account_number);
                return;
            } else {
                printf("Error: Insufficient funds.\n");
                return;
            }
        }
    }

    printf("Error: Account not found.\n");
}

int main() {
    add_account(123456, "John Doe", 1000.00);
    add_account(654321, "Jane Smith", 2000.00);

    print_accounts();

    deposit(123456, 500.00);
    withdraw(654321, 1000.00);

    print_accounts();

    return 0;
}