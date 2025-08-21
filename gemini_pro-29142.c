//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: immersive
// Immerse yourself in the realm of banking with this captivating record-keeping program.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Define the bank account structure.
typedef struct BankAccount {
    char name[50];     // Customer's name
    int accountNumber;  // Unique account number
    double balance;     // Account balance
} BankAccount;

// Create an array of bank accounts.
BankAccount accounts[100];

// Initialize the bank accounts.
void initializeAccounts() {
    for (int i = 0; i < 100; i++) {
        strcpy(accounts[i].name, "");
        accounts[i].accountNumber = 0;
        accounts[i].balance = 0.0;
    }
}

// Display the main menu.
void displayMainMenu() {
    printf("\nWelcome to the Bank Record System.\n");
    printf("----------------------------------\n");
    printf("1. Create a new account\n");
    printf("2. Deposit money\n");
    printf("3. Withdraw money\n");
    printf("4. Check balance\n");
    printf("5. Display all accounts\n");
    printf("6. Exit\n");
    printf("Enter your choice: ");
}

// Get the customer's choice.
int getChoice() {
    int choice;
    scanf("%d", &choice);
    return choice;
}

// Create a new bank account.
void createAccount() {
    printf("\nEnter your name: ");
    scanf("%s", accounts[99].name);
    printf("Enter your account number: ");
    scanf("%d", &accounts[99].accountNumber);
    printf("Enter your initial balance: ");
    scanf("%lf", &accounts[99].balance);
    printf("\nAccount created successfully!\n");
}

// Deposit money into an account.
void depositMoney() {
    int accountNumber;
    double amount;
    printf("\nEnter your account number: ");
    scanf("%d", &accountNumber);
    printf("Enter the amount to deposit: ");
    scanf("%lf", &amount);
    for (int i = 0; i < 100; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            accounts[i].balance += amount;
            printf("\nAmount deposited successfully!\n");
            return;
        }
    }
    printf("\nInvalid account number!\n");
}

// Withdraw money from an account.
void withdrawMoney() {
    int accountNumber;
    double amount;
    printf("\nEnter your account number: ");
    scanf("%d", &accountNumber);
    printf("Enter the amount to withdraw: ");
    scanf("%lf", &amount);
    for (int i = 0; i < 100; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            if (accounts[i].balance >= amount) {
                accounts[i].balance -= amount;
                printf("\nAmount withdrawn successfully!\n");
                return;
            } else {
                printf("\nInsufficient funds!\n");
                return;
            }
        }
    }
    printf("\nInvalid account number!\n");
}

// Check the balance of an account.
void checkBalance() {
    int accountNumber;
    printf("\nEnter your account number: ");
    scanf("%d", &accountNumber);
    for (int i = 0; i < 100; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            printf("\nYour balance is: %.2lf\n", accounts[i].balance);
            return;
        }
    }
    printf("\nInvalid account number!\n");
}

// Display all bank accounts.
void displayAllAccounts() {
    printf("\n%-20s %-20s %-20s\n", "Name", "Account Number", "Balance");
    for (int i = 0; i < 100; i++) {
        if (strlen(accounts[i].name) > 0) {
            printf("%-20s %-20d %-20.2lf\n", accounts[i].name, accounts[i].accountNumber, accounts[i].balance);
        }
    }
}

// Main function.
int main() {
    initializeAccounts();
    int choice;
    do {
        displayMainMenu();
        choice = getChoice();
        switch (choice) {
            case 1:
                createAccount();
                break;
            case 2:
                depositMoney();
                break;
            case 3:
                withdrawMoney();
                break;
            case 4:
                checkBalance();
                break;
            case 5:
                displayAllAccounts();
                break;
            case 6:
                printf("\nThank you for using the Bank Record System.\n");
                break;
            default:
                printf("\nInvalid choice!\n");
        }
    } while (choice != 6);
    return 0;
}