//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 100
#define MAX_NAME_LENGTH 50
#define MAX_AMOUNT_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int account_number;
    double balance;
} Account;

Account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void create_account(char* name) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(name, accounts[i].name) == 0) {
            printf("Account already exists.\n");
            return;
        }
    }
    strcpy(accounts[num_accounts].name, name);
    accounts[num_accounts].account_number = num_accounts + 1;
    accounts[num_accounts].balance = 0;
    num_accounts++;
}

void deposit(int account_number, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            accounts[i].balance += amount;
            printf("Deposit successful.\n");
            return;
        }
    }
    printf("Account not found.\n");
}

void withdraw(int account_number, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrawal successful.\n");
            } else {
                printf("Insufficient funds.\n");
            }
            return;
        }
    }
    printf("Account not found.\n");
}

void check_balance(int account_number) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            printf("Balance: $%.2f\n", accounts[i].balance);
            return;
        }
    }
    printf("Account not found.\n");
}

int main() {
    create_account("Alice");
    create_account("Bob");
    deposit(1, 1000);
    withdraw(1, 200);
    check_balance(1);
    check_balance(2);
    return 0;
}