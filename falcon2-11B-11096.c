//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: authentic
#include <stdio.h>
#include <stdlib.h>

// Structure to represent a bank account
struct BankAccount {
    int accountNumber;
    char name[50];
    float balance;
};

// Function to add money to an account
void addMoney(struct BankAccount *account, float amount) {
    account->balance += amount;
}

// Function to subtract money from an account
void subtractMoney(struct BankAccount *account, float amount) {
    account->balance -= amount;
}

// Function to display account details
void displayAccount(struct BankAccount *account) {
    printf("Account Number: %d\n", account->accountNumber);
    printf("Name: %s\n", account->name);
    printf("Balance: $%.2f\n", account->balance);
}

// Function to create a new account
struct BankAccount *createAccount(int accountNumber, char *name, float initialBalance) {
    struct BankAccount *account = malloc(sizeof(struct BankAccount));
    if (account == NULL) {
        fprintf(stderr, "Error: Unable to allocate memory for new account\n");
        exit(1);
    }

    account->accountNumber = accountNumber;
    strcpy(account->name, name);
    account->balance = initialBalance;

    return account;
}

// Main function
int main() {
    struct BankAccount *account = createAccount(12345, "John Doe", 1000.00);

    addMoney(account, 500.00);
    displayAccount(account);

    subtractMoney(account, 200.00);
    displayAccount(account);

    free(account);

    return 0;
}