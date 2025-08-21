//GPT-4o-mini DATASET v1.0 Category: Banking Record System ; Style: post-apocalyptic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define NAME_LENGTH 50
#define VERSION "1.0"

typedef struct {
    char name[NAME_LENGTH];
    int accountNumber;
    double balance;
} BankAccount;

BankAccount accounts[MAX_ACCOUNTS];
int accountCount = 0;

void initializeAccounts() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].accountNumber = -1; // indicating an empty slot
        accounts[i].balance = 0.0;
        strcpy(accounts[i].name, "");
    }
}

void createAccount() {
    if (accountCount >= MAX_ACCOUNTS) {
        printf("No more accounts can be created. Maximum limit reached.\n");
        return;
    }

    BankAccount newAccount;
    newAccount.accountNumber = accountCount + 1;

    printf("Enter your name for the account holder: ");
    scanf("%s", newAccount.name);
    
    newAccount.balance = 0.0;

    accounts[accountCount] = newAccount;
    accountCount++;

    printf("Account successfully created. Your account number is %d\n", newAccount.accountNumber);
}

void viewAccounts() {
    printf("Post-Apocalyptic Banking System - Accounts Overview\n");
    printf("-------------------------------------------------\n");
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber != -1) {
            printf("Account Number: %d | Name: %s | Balance: %.2f\n", 
                    accounts[i].accountNumber, 
                    accounts[i].name, 
                    accounts[i].balance);
        }
    }
}

void depositFunds() {
    int accountNumber;
    double amount;

    printf("Enter account number to deposit into: ");
    scanf("%d", &accountNumber);

    if (accountNumber < 1 || accountNumber > accountCount || accounts[accountNumber - 1].accountNumber == -1) {
        printf("Invalid account number\n");
        return;
    }

    printf("Enter amount to deposit: ");
    scanf("%lf", &amount);

    if (amount <= 0) {
        printf("Invalid deposit amount\n");
        return;
    }

    accounts[accountNumber - 1].balance += amount;
    printf("Successfully deposited %.2f to account number %d.\n", amount, accountNumber);
}

void withdrawFunds() {
    int accountNumber;
    double amount;

    printf("Enter account number to withdraw from: ");
    scanf("%d", &accountNumber);

    if (accountNumber < 1 || accountNumber > accountCount || accounts[accountNumber - 1].accountNumber == -1) {
        printf("Invalid account number\n");
        return;
    }

    printf("Enter amount to withdraw: ");
    scanf("%lf", &amount);

    if (amount <= 0) {
        printf("Invalid withdrawal amount\n");
        return;
    }

    if (amount > accounts[accountNumber - 1].balance) {
        printf("Insufficient funds in account number %d\n", accountNumber);
        return;
    }

    accounts[accountNumber - 1].balance -= amount;
    printf("Successfully withdrew %.2f from account number %d.\n", amount, accountNumber);
}

int main() {
    int choice;

    initializeAccounts();

    while (1) {
        printf("\nWelcome to the Post-Apocalyptic Banking System v%s\n", VERSION);
        printf("1. Create Account\n");
        printf("2. View Accounts\n");
        printf("3. Deposit Funds\n");
        printf("4. Withdraw Funds\n");
        printf("5. Exit\n");
        printf("================================\n");
        printf("Select an option: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                viewAccounts();
                break;
            case 3:
                depositFunds();
                break;
            case 4:
                withdrawFunds();
                break;
            case 5:
                printf("Shutting down... Stay safe out there!\n");
                exit(0);
            default:
                printf("Invalid option. Try again.\n");
        }
    }

    return 0;
}