//MISTRAL-7B DATASET v1.0 Category: Banking Record System ; Style: interoperable
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 100
#define MAX_NAME_LENGTH 50
#define MAX_TRANSACTION_DETAILS 10

typedef struct {
    char name[MAX_NAME_LENGTH];
    int accountNumber;
    float balance;
} Account;

typedef struct {
    int accountNumber;
    float amount;
    char description[MAX_TRANSACTION_DETAILS * 50];
} Transaction;

Account accounts[MAX_ACCOUNTS];
int accountCount = 0;

void createAccount(char *name, int accountNumber) {
    if (accountCount >= MAX_ACCOUNTS) {
        printf("Error: Maximum number of accounts reached.\n");
        return;
    }

    strcpy(accounts[accountCount].name, name);
    accounts[accountCount].accountNumber = accountNumber;
    accounts[accountCount].balance = 0.0;

    accountCount++;
}

void deposit(int accountNumber, float amount, char *description) {
    int index = -1;

    for (int i = 0; i < accountCount; i++) {
        if (accounts[i].accountNumber == accountNumber) {
            index = i;
            break;
        }
    }

    if (index == -1) {
        printf("Error: Account not found.\n");
        return;
    }

    accounts[index].balance += amount;

    Transaction newTransaction;
    strcpy(newTransaction.description, description);
    newTransaction.accountNumber = accountNumber;
    newTransaction.amount = amount;

    // Assuming we have a dynamic array for transactions or a linked list
    // Implement it according to your data structure.

    // For this example, just print the transaction details for simplicity.
    printf("Transaction Details:\n");
    printf("Account Number: %d\n", accountNumber);
    printf("Description: %s\n", description);
    printf("Amount: %.2f\n", amount);
    printf("New Balance: %.2f\n", accounts[index].balance);
}

int main() {
    createAccount("John Doe", 12345);
    createAccount("Jane Doe", 67890);

    deposit(12345, 1000.0, "Salary");
    deposit(67890, 500.0, "Groceries");

    return 0;
}