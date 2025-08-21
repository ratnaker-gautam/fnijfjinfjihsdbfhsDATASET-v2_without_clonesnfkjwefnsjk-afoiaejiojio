//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: all-encompassing
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define ACCOUNT_SIZE 50

typedef struct {
    char name[ACCOUNT_SIZE];
    char account_number[15];
    float balance;
} Account;

Account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void add_account(char *name, char *account_number, float initial_balance) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Max number of accounts reached.\n");
        return;
    }

    strcpy(accounts[num_accounts].name, name);
    strcpy(accounts[num_accounts].account_number, account_number);
    accounts[num_accounts].balance = initial_balance;

    num_accounts++;
}

void deposit(int account_index, float amount) {
    if (account_index < 0 || account_index >= num_accounts) {
        printf("Error: Invalid account index.\n");
        return;
    }

    accounts[account_index].balance += amount;
}

void withdraw(int account_index, float amount) {
    if (account_index < 0 || account_index >= num_accounts) {
        printf("Error: Invalid account index.\n");
        return;
    }

    if (accounts[account_index].balance < amount) {
        printf("Error: Insufficient balance.\n");
        return;
    }

    accounts[account_index].balance -= amount;
}

void print_account(int account_index) {
    if (account_index < 0 || account_index >= num_accounts) {
        printf("Error: Invalid account index.\n");
        return;
    }

    printf("Account %s (Balance: $%.2f)\n", accounts[account_index].account_number, accounts[account_index].balance);
}

int main() {
    add_account("John Doe", "123456789", 1000.0);
    add_account("Jane Doe", "987654321", 500.0);

    deposit(0, 200.0);
    withdraw(1, 100.0);

    print_account(0);
    print_account(1);

    return 0;
}