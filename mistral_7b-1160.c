//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: single-threaded
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define ACCOUNT_SIZE 50

typedef struct {
    char name[ACCOUNT_SIZE];
    int accountNumber;
    float balance;
} Account;

Account accounts[MAX_ACCOUNTS];

void initializeAccounts() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        strcpy(accounts[i].name, "");
        accounts[i].accountNumber = -1;
        accounts[i].balance = 0.0;
    }
}

int findEmptyAccount() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].accountNumber == -1) {
            return i;
        }
    }
    return -1;
}

void deposit(int accountNumber, float amount) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            accounts[i].balance += amount;
            return;
        }
    }
    printf("Account not found.\n");
    exit(1);
}

void withdraw(int accountNumber, float amount) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
            } else {
                printf("Insufficient balance.\n");
                exit(1);
            }
            return;
        }
    }
    printf("Account not found.\n");
    exit(1);
}

void createAccount(char *name) {
    int index = findEmptyAccount();
    if (index == -1) {
        printf("Maximum number of accounts reached.\n");
        exit(1);
    }
    strcpy(accounts[index].name, name);
    accounts[index].accountNumber = index;
}

void printAccounts() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].accountNumber != -1) {
            printf("Account %d: %s, Balance: %.2f\n", accounts[i].accountNumber, accounts[i].name, accounts[i].balance);
        }
    }
}

int main() {
    initializeAccounts();

    createAccount("John Doe");
    createAccount("Jane Doe");

    deposit(1, 500.0);
    deposit(2, 1000.0);

    printAccounts();

    withdraw(1, 200.0);
    withdraw(2, 500.0);

    printAccounts();

    return 0;
}