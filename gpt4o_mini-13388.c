//GPT-4o-mini DATASET v1.0 Category: Banking Record System ; Style: systematic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100

typedef struct {
    int accountNumber;
    char name[50];
    float balance;
} Account;

Account accounts[MAX_ACCOUNTS];
int accountCount = 0;

void createAccount();
void deposit();
void withdraw();
void viewAccount();
void displayMenu();
void initializeAccounts();

int main() {
    initializeAccounts();
    int choice;

    do {
        displayMenu();
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1: createAccount(); break;
            case 2: deposit(); break;
            case 3: withdraw(); break;
            case 4: viewAccount(); break;
            case 5: printf("Exiting... Thank you for using our Banking System!\n"); break;
            default: printf("Invalid choice. Please try again.\n"); break;
        }
    } while (choice != 5);

    return 0;
}

void initializeAccounts() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].accountNumber = -1; // Initialize to -1 to indicate unused accounts
    }
}

void displayMenu() {
    printf("\n--- Banking Record System Menu ---\n");
    printf("1. Create Account\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. View Account Details\n");
    printf("5. Exit\n");
}

void createAccount() {
    if (accountCount >= MAX_ACCOUNTS) {
        printf("Account limit reached. Cannot create more accounts.\n");
        return;
    }
    
    Account newAccount;
    newAccount.accountNumber = accountCount + 1; // Simple account numbering
    printf("Enter your name: ");
    scanf(" %[^\n]s", newAccount.name);
    newAccount.balance = 0.0f; // Initial balance is set to 0.0

    accounts[accountCount++] = newAccount;
    printf("Account created successfully! Your account number is %d\n", newAccount.accountNumber);
}

void deposit() {
    int accountNum;
    float amount;

    printf("Enter account number: ");
    scanf("%d", &accountNum);
    
    if (accountNum < 1 || accountNum > accountCount || accounts[accountNum - 1].accountNumber == -1) {
        printf("Invalid account number.\n");
        return;
    }

    printf("Enter amount to deposit: ");
    scanf("%f", &amount);
    if (amount <= 0) {
        printf("Invalid deposit amount.\n");
        return;
    }

    accounts[accountNum - 1].balance += amount;
    printf("Successfully deposited %.2f into account number %d\n", amount, accountNum);
}

void withdraw() {
    int accountNum;
    float amount;

    printf("Enter account number: ");
    scanf("%d", &accountNum);
    
    if (accountNum < 1 || accountNum > accountCount || accounts[accountNum - 1].accountNumber == -1) {
        printf("Invalid account number.\n");
        return;
    }

    printf("Enter amount to withdraw: ");
    scanf("%f", &amount);
    if (amount <= 0 || amount > accounts[accountNum - 1].balance) {
        printf("Invalid withdrawal amount or insufficient balance.\n");
        return;
    }

    accounts[accountNum - 1].balance -= amount;
    printf("Successfully withdrew %.2f from account number %d\n", amount, accountNum);
}

void viewAccount() {
    int accountNum;

    printf("Enter account number: ");
    scanf("%d", &accountNum);
    
    if (accountNum < 1 || accountNum > accountCount || accounts[accountNum - 1].accountNumber == -1) {
        printf("Invalid account number.\n");
        return;
    }

    Account acc = accounts[accountNum - 1];
    printf("Account Number: %d\n", acc.accountNumber);
    printf("Account Holder Name: %s\n", acc.name);
    printf("Account Balance: %.2f\n", acc.balance);
}