//Falcon-180B DATASET v1.0 Category: Personal Finance Planner ; Style: introspective
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

// Account struct
typedef struct {
    char name[50];
    int balance;
    int transactions[MAX_TRANSACTIONS];
    int numTransactions;
} Account;

// Function prototypes
void createAccount(Account* account);
void deposit(Account* account);
void withdraw(Account* account);
void printTransactions(Account* account);
int main() {
    int choice;
    Account accounts[MAX_ACCOUNTS];
    int numAccounts = 0;

    do {
        printf("\nPersonal Finance Planner\n");
        printf("1. Create Account\n");
        printf("2. Deposit\n");
        printf("3. Withdraw\n");
        printf("4. Print Transactions\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                if (numAccounts < MAX_ACCOUNTS) {
                    createAccount(&accounts[numAccounts]);
                    numAccounts++;
                } else {
                    printf("Error: Maximum number of accounts reached.\n");
                }
                break;
            case 2:
                printf("Enter account name: ");
                scanf("%s", accounts[0].name);
                deposit(&accounts[0]);
                break;
            case 3:
                printf("Enter account name: ");
                scanf("%s", accounts[0].name);
                withdraw(&accounts[0]);
                break;
            case 4:
                printf("Enter account name: ");
                scanf("%s", accounts[0].name);
                printTransactions(&accounts[0]);
                break;
            case 5:
                printf("Exiting program...\n");
                break;
            default:
                printf("Invalid choice.\n");
        }

    } while (choice!= 5);

    return 0;
}

// Function to create a new account
void createAccount(Account* account) {
    printf("Enter account name: ");
    scanf("%s", account->name);
    account->balance = 0;
    account->numTransactions = 0;
}

// Function to deposit money into an account
void deposit(Account* account) {
    int choice;
    printf("1. Deposit money\n");
    printf("2. View balance\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            printf("Enter amount to deposit: ");
            scanf("%d", &account->transactions[account->numTransactions]);
            account->balance += account->transactions[account->numTransactions];
            account->numTransactions++;
            break;
        case 2:
            printf("Current balance: $%d\n", account->balance);
            break;
        default:
            printf("Invalid choice.\n");
    }
}

// Function to withdraw money from an account
void withdraw(Account* account) {
    int choice;
    printf("1. Withdraw money\n");
    printf("2. View balance\n");
    printf("Enter your choice: ");
    scanf("%d", &choice);

    switch (choice) {
        case 1:
            if (account->balance >= account->transactions[account->numTransactions]) {
                printf("Enter amount to withdraw: ");
                scanf("%d", &account->transactions[account->numTransactions]);
                account->balance -= account->transactions[account->numTransactions];
                account->numTransactions++;
            } else {
                printf("Insufficient funds.\n");
            }
            break;
        case 2:
            printf("Current balance: $%d\n", account->balance);
            break;
        default:
            printf("Invalid choice.\n");
    }
}

// Function to print transactions for an account
void printTransactions(Account* account) {
    int i;
    for (i = 0; i < account->numTransactions; i++) {
        printf("Transaction %d: $%d\n", i+1, account->transactions[i]);
    }
}