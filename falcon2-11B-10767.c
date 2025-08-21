//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: realistic
#include <stdio.h>
#include <stdlib.h>

// Define the structure for a bank account
struct BankAccount {
    int accountNumber;
    char accountType[20];
    double balance;
};

// Function to create a new bank account
struct BankAccount* createAccount(int accountNumber, char* accountType, double balance) {
    struct BankAccount* newAccount = (struct BankAccount*) malloc(sizeof(struct BankAccount));
    if (newAccount == NULL) {
        printf("Failed to allocate memory\n");
        return NULL;
    }

    newAccount->accountNumber = accountNumber;
    strcpy(newAccount->accountType, accountType);
    newAccount->balance = balance;

    return newAccount;
}

// Function to deposit money into an account
void deposit(struct BankAccount* account, double amount) {
    if (amount <= 0) {
        printf("Invalid amount: must be greater than zero\n");
        return;
    }

    account->balance += amount;
}

// Function to withdraw money from an account
void withdraw(struct BankAccount* account, double amount) {
    if (amount <= 0) {
        printf("Invalid amount: must be greater than zero\n");
        return;
    }

    if (account->balance < amount) {
        printf("Insufficient funds\n");
        return;
    }

    account->balance -= amount;
}

// Function to display the details of a bank account
void display(struct BankAccount* account) {
    printf("Account Number: %d\n", account->accountNumber);
    printf("Account Type: %s\n", account->accountType);
    printf("Balance: $%.2f\n", account->balance);
}

int main() {
    // Create a new bank account
    struct BankAccount* account = createAccount(12345, "Checking", 1000.00);
    if (account == NULL) {
        return 1;
    }

    // Deposit some money into the account
    deposit(account, 500.00);

    // Withdraw some money from the account
    withdraw(account, 250.00);

    // Display the details of the account
    display(account);

    // Free the memory allocated for the account
    free(account);

    return 0;
}