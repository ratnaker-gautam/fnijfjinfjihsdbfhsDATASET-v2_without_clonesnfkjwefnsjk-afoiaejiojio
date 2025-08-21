//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: happy
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a bank account
typedef struct {
    char accountNumber[20];
    char accountHolderName[50];
    float balance;
} Account;

// Function to initialize a bank account
Account* initAccount(char accountNumber[], char accountHolderName[], float balance) {
    Account* account = (Account*)malloc(sizeof(Account));
    if (account == NULL) {
        fprintf(stderr, "Memory allocation failed!\n");
        exit(EXIT_FAILURE);
    }
    strcpy(account->accountNumber, accountNumber);
    strcpy(account->accountHolderName, accountHolderName);
    account->balance = balance;
    return account;
}

// Function to display a bank account
void displayAccount(Account* account) {
    printf("Account Number: %s\n", account->accountNumber);
    printf("Account Holder Name: %s\n", account->accountHolderName);
    printf("Balance: %.2f\n", account->balance);
}

// Function to deposit money into a bank account
void deposit(Account* account, float amount) {
    account->balance += amount;
}

// Function to withdraw money from a bank account
void withdraw(Account* account, float amount) {
    if (amount > account->balance) {
        printf("Insufficient funds!\n");
    } else {
        account->balance -= amount;
    }
}

int main() {
    // Create a bank account
    char accountNumber[] = "1234567890";
    char accountHolderName[] = "John Doe";
    float balance = 1000.00;
    Account* account = initAccount(accountNumber, accountHolderName, balance);

    // Display the account details
    displayAccount(account);

    // Deposit money into the account
    deposit(account, 500.00);

    // Display the updated account details
    displayAccount(account);

    // Withdraw money from the account
    withdraw(account, 200.00);

    // Display the updated account details
    displayAccount(account);

    // Clean up
    free(account);

    return 0;
}