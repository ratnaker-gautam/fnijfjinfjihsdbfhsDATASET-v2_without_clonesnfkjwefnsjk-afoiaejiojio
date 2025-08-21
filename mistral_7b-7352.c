//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: synchronous
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 1000
#define MAX_NAME_LENGTH 50
#define MAX_BALANCE 1000000

typedef struct Account {
    char name[MAX_NAME_LENGTH];
    int accountNumber;
    float balance;
} Account;

Account accounts[MAX_ACCOUNTS];

int findEmptyAccount();
void deposit(int accountNumber, float amount);
void withdraw(int accountNumber, float amount);
void printAccounts();

int main() {
    int choice, accountNumber;
    float amount;

    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        strcpy(accounts[i].name, "");
        accounts[i].accountNumber = -1;
        accounts[i].balance = 0;
    }

    while (1) {
        printf("\n1. Deposit\n");
        printf("2. Withdraw\n");
        printf("3. Print Accounts\n");
        printf("4. Exit\n");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                printf("Enter account number: ");
                scanf("%d", &accountNumber);
                if (accounts[accountNumber].accountNumber == -1) {
                    printf("Account not found. Creating new account...\n");
                    int index = findEmptyAccount();
                    strcpy(accounts[index].name, "");
                    accounts[index].accountNumber = accountNumber;
                }
                printf("Enter amount to deposit: ");
                scanf("%f", &amount);
                deposit(accountNumber, amount);
                break;
            case 2:
                printf("Enter account number: ");
                scanf("%d", &accountNumber);
                if (accounts[accountNumber].accountNumber != -1) {
                    printf("Enter amount to withdraw: ");
                    scanf("%f", &amount);
                    withdraw(accountNumber, amount);
                } else {
                    printf("Account not found.\n");
                }
                break;
            case 3:
                printAccounts();
                break;
            case 4:
                exit(0);
            default:
                printf("Invalid choice.\n");
        }
    }

    return 0;
}

int findEmptyAccount() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].accountNumber == -1) {
            return i;
        }
    }

    printf("Error: Could not find an empty account.\n");
    exit(1);
}

void deposit(int accountNumber, float amount) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            accounts[i].balance += amount;
            printf("Deposit successful.\n");
            break;
        }
    }
}

void withdraw(int accountNumber, float amount) {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("Withdrawal successful.\n");
            } else {
                printf("Insufficient balance.\n");
            }
            break;
        }
    }
}

void printAccounts() {
    printf("\nAccounts:\n");
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        if (accounts[i].accountNumber != -1) {
            printf("Account %d: %s, Balance: %.2f\n", accounts[i].accountNumber, accounts[i].name, accounts[i].balance);
        }
    }
}