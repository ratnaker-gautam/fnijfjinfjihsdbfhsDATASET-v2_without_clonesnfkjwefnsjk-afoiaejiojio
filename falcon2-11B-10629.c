//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: light-weight
#include <stdio.h>
#include <stdlib.h>

// Structure to store bank account details
typedef struct {
    int accountNumber;
    char name[50];
    double balance;
} BankAccount;

// Function to add two bank accounts
BankAccount add(BankAccount a, BankAccount b) {
    return (BankAccount){
       .accountNumber = a.accountNumber + b.accountNumber,
       .name = a.name,
       .balance = a.balance + b.balance
    };
}

// Function to subtract two bank accounts
BankAccount subtract(BankAccount a, BankAccount b) {
    return (BankAccount){
       .accountNumber = a.accountNumber - b.accountNumber,
       .name = a.name,
       .balance = a.balance - b.balance
    };
}

// Function to deposit money into a bank account
BankAccount deposit(BankAccount a, double amount) {
    return (BankAccount){
       .accountNumber = a.accountNumber,
       .name = a.name,
       .balance = a.balance + amount
    };
}

// Function to withdraw money from a bank account
BankAccount withdraw(BankAccount a, double amount) {
    return (BankAccount){
       .accountNumber = a.accountNumber,
       .name = a.name,
       .balance = a.balance - amount
    };
}

int main() {
    BankAccount account1 = (BankAccount){
       .accountNumber = 12345,
       .name = "John",
       .balance = 1000.00
    };

    BankAccount account2 = (BankAccount){
       .accountNumber = 67890,
       .name = "Jane",
       .balance = 2000.00
    };

    BankAccount account3 = add(account1, account2);
    printf("Added accounts: %d %s, Balance: $%.2f\n", account3.accountNumber, account3.name, account3.balance);

    account3 = subtract(account1, account2);
    printf("Subtracted accounts: %d %s, Balance: $%.2f\n", account3.accountNumber, account3.name, account3.balance);

    account3 = deposit(account1, 500.00);
    printf("Deposited $500.00: %d %s, Balance: $%.2f\n", account3.accountNumber, account3.name, account3.balance);

    account3 = withdraw(account1, 300.00);
    printf("Withdrew $300.00: %d %s, Balance: $%.2f\n", account3.accountNumber, account3.name, account3.balance);

    return 0;
}