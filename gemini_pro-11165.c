//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: retro
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100

typedef struct {
    char name[50];
    char account_number[20];
    double balance;
} account_t;

account_t accounts[MAX_ACCOUNTS];
int num_accounts = 0;

void add_account(char *name, char *account_number, double balance) {
    strcpy(accounts[num_accounts].name, name);
    strcpy(accounts[num_accounts].account_number, account_number);
    accounts[num_accounts].balance = balance;
    num_accounts++;
}

void print_accounts() {
    for (int i = 0; i < num_accounts; i++) {
        printf("%s %s %.2f\n", accounts[i].name, accounts[i].account_number, accounts[i].balance);
    }
}

void deposit(char *account_number, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].account_number, account_number) == 0) {
            accounts[i].balance += amount;
            return;
        }
    }
    printf("Account not found\n");
}

void withdraw(char *account_number, double amount) {
    for (int i = 0; i < num_accounts; i++) {
        if (strcmp(accounts[i].account_number, account_number) == 0) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                return;
            } else {
                printf("Insufficient funds\n");
                return;
            }
        }
    }
    printf("Account not found\n");
}

int main() {
    add_account("John Doe", "1234567890", 1000.00);
    add_account("Jane Smith", "0987654321", 2000.00);
    add_account("Bill Jones", "9876543210", 3000.00);

    print_accounts();

    deposit("1234567890", 500.00);
    withdraw("0987654321", 1000.00);

    print_accounts();

    return 0;
}