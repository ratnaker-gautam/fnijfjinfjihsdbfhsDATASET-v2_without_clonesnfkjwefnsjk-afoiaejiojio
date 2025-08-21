//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: shocked
/*
 *  Unique C Banking Record System Example Program
 *  by [Your Name]
 *
 *  This program demonstrates a simple banking record system
 *  using C programming language.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 1000
#define MAX_NAME_LEN 25
#define MAX_ACCOUNT_LEN 20

struct account {
    char name[MAX_NAME_LEN];
    char account_number[MAX_ACCOUNT_LEN];
    int balance;
};

struct account accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void add_account(struct account account) {
    if (num_accounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }
    accounts[num_accounts++] = account;
}

void print_accounts() {
    for (int i = 0; i < num_accounts; i++) {
        printf("Account %d:\n", i + 1);
        printf("Name: %s\n", accounts[i].name);
        printf("Account Number: %s\n", accounts[i].account_number);
        printf("Balance: %d\n\n", accounts[i].balance);
    }
}

void deposit(int account_number, int amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].account_number, account_number) == 0) {
            accounts[i].balance += amount;
            printf("Deposited %d into account %s.\n", amount, account_number);
            return;
        }
    }
    printf("Error: Account number not found.\n");
}

void withdraw(int account_number, int amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].account_number, account_number) == 0) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrawn %d from account %s.\n", amount, account_number);
                return;
            } else {
                printf("Error: Insufficient balance.\n");
                return;
            }
        }
    }
    printf("Error: Account number not found.\n");
}

int main() {
    struct account account1 = {"John Doe", "1234567890", 1000};
    struct account account2 = {"Jane Doe", "9876543210", 2000};
    add_account(account1);
    add_account(account2);

    deposit("1234567890", 500);
    withdraw("9876543210", 1000);

    print_accounts();

    return 0;
}