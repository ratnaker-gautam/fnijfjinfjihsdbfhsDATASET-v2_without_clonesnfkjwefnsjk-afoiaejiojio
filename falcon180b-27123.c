//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_NAME_LEN 50
#define MAX_AMOUNT_LEN 10

typedef struct {
    char name[MAX_NAME_LEN];
    int account_number;
    float balance;
} Account;

Account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void create_account(char* name) {
    Account* new_account = &accounts[num_accounts];
    strcpy(new_account->name, name);
    new_account->account_number = num_accounts + 1;
    new_account->balance = 0.0;
    num_accounts++;
}

void deposit(int account_number, float amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            accounts[i].balance += amount;
            printf("Deposit of $%.2f made to account #%d\n", amount, account_number);
            return;
        }
    }
    printf("Invalid account number.\n");
}

void withdraw(int account_number, float amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrawal of $%.2f made from account #%d\n", amount, account_number);
            } else {
                printf("Insufficient funds.\n");
            }
            return;
        }
    }
    printf("Invalid account number.\n");
}

void check_balance(int account_number) {
    for (int i = 0; i < num_accounts; i++) {
        if (accounts[i].account_number == account_number) {
            printf("Balance of account #%d: $%.2f\n", account_number, accounts[i].balance);
            return;
        }
    }
    printf("Invalid account number.\n");
}

int main() {
    create_account("John Doe");
    create_account("Jane Smith");
    deposit(1, 1000.00);
    withdraw(2, 500.00);
    check_balance(1);
    check_balance(2);
    return 0;
}