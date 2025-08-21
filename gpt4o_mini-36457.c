//GPT-4o-mini DATASET v1.0 Category: Banking Record System ; Style: optimized
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define NAME_LENGTH 50
#define PASSWORD_LENGTH 20

typedef struct {
    int accountNumber;
    char name[NAME_LENGTH];
    float balance;
    char password[PASSWORD_LENGTH];
} BankAccount;

BankAccount accounts[MAX_ACCOUNTS];
int accountCount = 0;

void initializeAccounts() {
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].accountNumber = -1;  // -1 indicates empty account
    }
}

int createAccount() {
    if (accountCount >= MAX_ACCOUNTS) {
        printf("Maximum account limit reached.\n");
        return -1;
    }
    
    BankAccount newAccount;
    newAccount.accountNumber = accountCount + 1; // Assigning account number
    printf("Enter Name: ");
    scanf("%s", newAccount.name);
    printf("Enter Password: ");
    scanf("%s", newAccount.password);
    newAccount.balance = 0.0; // Initial balance

    accounts[accountCount++] = newAccount;
    printf("Account created successfully! Your account number is %d.\n", newAccount.accountNumber);
    return newAccount.accountNumber;
}

int findAccount(int accountNumber) {
    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            return i;
        }
    }
    return -1;
}

void displayAccount(int index) {
    printf("Account Number: %d\n", accounts[index].accountNumber);
    printf("Name: %s\n", accounts[index].name);
    printf("Balance: %.2f\n", accounts[index].balance);
}

void deposit(int index) {
    float amount;
    printf("Enter deposit amount: ");
    scanf("%f", &amount);
    if (amount < 0) {
        printf("Invalid amount. Please enter a positive number.\n");
    } else {
        accounts[index].balance += amount;
        printf("Deposit successful! New balance: %.2f\n", accounts[index].balance);
    }
}

void withdraw(int index) {
    float amount;
    printf("Enter withdrawal amount: ");
    scanf("%f", &amount);
    if (amount < 0) {
        printf("Invalid amount. Please enter a positive number.\n");
    } else if (amount > accounts[index].balance) {
        printf("Insufficient funds! Current balance: %.2f\n", accounts[index].balance);
    } else {
        accounts[index].balance -= amount;
        printf("Withdrawal successful! New balance: %.2f\n", accounts[index].balance);
    }
}

void accountMenu(int index) {
    int choice;
    do {
        printf("\nWelcome %s! Choose an option:\n", accounts[index].name);
        printf("1. View Account Details\n");
        printf("2. Deposit Money\n");
        printf("3. Withdraw Money\n");
        printf("4. Logout\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                displayAccount(index);
                break;
            case 2:
                deposit(index);
                break;
            case 3:
                withdraw(index);
                break;
            case 4:
                printf("Logging out...\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 4);
}

int login() {
    int accountNumber;
    char password[PASSWORD_LENGTH];
    printf("Enter your account number: ");
    scanf("%d", &accountNumber);
    
    int index = findAccount(accountNumber);
    if (index == -1) {
        printf("Account not found.\n");
        return -1;
    }

    printf("Enter your password: ");
    scanf("%s", password);
    if (strcmp(accounts[index].password, password) == 0) {
        return index; // Successful login
    } else {
        printf("Incorrect password.\n");
        return -1;
    }
}

int main() {
    initializeAccounts();
    int choice;

    do {
        printf("\n--- Main Menu ---\n");
        printf("1. Create Account\n");
        printf("2. Login\n");
        printf("3. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2: {
                int loggedInIndex = login();
                if (loggedInIndex != -1) {
                    accountMenu(loggedInIndex);
                }
                break;
            }
            case 3:
                printf("Exiting the system. Thank you!\n");
                break;
            default:
                printf("Invalid choice! Please try again.\n");
        }
    } while (choice != 3);

    return 0;
}