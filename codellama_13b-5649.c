//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: high level of detail
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Structure to represent a bank account
typedef struct {
    int account_number;
    char name[50];
    double balance;
} BankAccount;

// Structure to represent a transaction
typedef struct {
    int account_number;
    double amount;
    char type; // 'd' for deposit, 'w' for withdrawal
} Transaction;

// Function to add a transaction to the account
void add_transaction(BankAccount *account, Transaction *transaction) {
    // Check if the transaction type is valid
    if (transaction->type != 'd' && transaction->type != 'w') {
        printf("Invalid transaction type.\n");
        return;
    }

    // Check if the transaction amount is valid
    if (transaction->amount <= 0) {
        printf("Invalid transaction amount.\n");
        return;
    }

    // Check if the transaction account number is valid
    if (transaction->account_number != account->account_number) {
        printf("Invalid transaction account number.\n");
        return;
    }

    // Update the balance based on the transaction type
    if (transaction->type == 'd') {
        account->balance += transaction->amount;
    } else {
        account->balance -= transaction->amount;
    }

    // Print the updated balance
    printf("Balance: $%.2f\n", account->balance);
}

int main() {
    // Create a bank account with a starting balance of $1000
    BankAccount account = {
        .account_number = 12345,
        .name = "John Doe",
        .balance = 1000.00
    };

    // Create a transaction to deposit $500
    Transaction transaction = {
        .account_number = 12345,
        .amount = 500.00,
        .type = 'd'
    };

    // Add the transaction to the account
    add_transaction(&account, &transaction);

    // Create a transaction to withdraw $200
    transaction.amount = 200.00;
    transaction.type = 'w';

    // Add the transaction to the account
    add_transaction(&account, &transaction);

    return 0;
}