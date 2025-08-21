//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: calm
#include <stdio.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_NAME_LENGTH 50
#define MAX_ACCOUNT_NUMBER_LENGTH 10
#define MAX_BALANCE_LENGTH 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    char accountNumber[MAX_ACCOUNT_NUMBER_LENGTH];
    float balance;
} Account;

Account accounts[MAX_ACCOUNTS];
int numAccounts = 0;

void createAccount(char* name, char* accountNumber, float balance) {
    if (numAccounts >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    strcpy(accounts[numAccounts].name, name);
    strcpy(accounts[numAccounts].accountNumber, accountNumber);
    accounts[numAccounts].balance = balance;

    numAccounts++;
}

void deposit(char* accountNumber, float amount) {
    int i;

    for (i = 0; i < numAccounts; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            accounts[i].balance += amount;
            printf("Deposit of $%.2f made to account %s.\n", amount, accounts[i].accountNumber);
            break;
        }
    }
}

void withdraw(char* accountNumber, float amount) {
    int i;

    for (i = 0; i < numAccounts; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrawal of $%.2f made from account %s.\n", amount, accounts[i].accountNumber);
            } else {
                printf("Insufficient balance in account %s.\n", accounts[i].accountNumber);
            }
            break;
        }
    }
}

void checkBalance(char* accountNumber) {
    int i;

    for (i = 0; i < numAccounts; i++) {
        if (strcmp(accounts[i].accountNumber, accountNumber) == 0) {
            printf("Balance of account %s is $%.2f.\n", accounts[i].accountNumber, accounts[i].balance);
            break;
        }
    }
}

int main() {
    createAccount("John Doe", "123456789", 1000.00);
    createAccount("Jane Doe", "987654321", 500.00);

    deposit("123456789", 200.00);
    withdraw("987654321", 50.00);

    checkBalance("123456789");
    checkBalance("987654321");

    return 0;
}