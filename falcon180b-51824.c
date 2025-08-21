//Falcon-180B DATASET v1.0 Category: Banking Record System ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a structure for a bank account
typedef struct {
    int account_number;
    char name[50];
    float balance;
    time_t creation_date;
} BankAccount;

// Create a new bank account
void create_account(BankAccount* account, int account_number) {
    account->account_number = account_number;
    account->balance = 0.0;
    time(&account->creation_date);
    printf("Account created with number %d\n", account_number);
}

// Deposit money into an account
void deposit(BankAccount* account, float amount) {
    account->balance += amount;
    printf("Deposit of $%.2f made to account %d\n", amount, account->account_number);
}

// Withdraw money from an account
void withdraw(BankAccount* account, float amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
        printf("Withdrawal of $%.2f made from account %d\n", amount, account->account_number);
    } else {
        printf("Insufficient funds in account %d\n", account->account_number);
    }
}

// Print account information
void print_account(BankAccount* account) {
    printf("Account number: %d\n", account->account_number);
    printf("Name: %s\n", account->name);
    printf("Balance: $%.2f\n", account->balance);
    printf("Creation date: %s", ctime(&account->creation_date));
}

int main() {
    BankAccount account;
    create_account(&account, 123456);
    deposit(&account, 1000.00);
    withdraw(&account, 500.00);
    print_account(&account);
    return 0;
}