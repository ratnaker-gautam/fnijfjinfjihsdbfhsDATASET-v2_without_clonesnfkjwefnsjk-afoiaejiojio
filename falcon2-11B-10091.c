//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: careful
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

// Define a struct to hold information about a bank account
typedef struct {
    char account_name[50];
    double balance;
} bank_account;

// Define a function to open a new bank account
bank_account* open_account(char* name, double initial_balance) {
    bank_account* new_account = (bank_account*)malloc(sizeof(bank_account));
    if (new_account == NULL) {
        fprintf(stderr, "Failed to allocate memory for new account\n");
        exit(1);
    }
    strcpy(new_account->account_name, name);
    new_account->balance = initial_balance;
    return new_account;
}

// Define a function to deposit money into an account
void deposit(bank_account* account, double amount) {
    account->balance += amount;
}

// Define a function to withdraw money from an account
void withdraw(bank_account* account, double amount) {
    if (account->balance >= amount) {
        account->balance -= amount;
    } else {
        fprintf(stderr, "Insufficient funds\n");
        exit(1);
    }
}

// Define a function to display account information
void display_account(bank_account* account) {
    printf("Account Name: %s\n", account->account_name);
    printf("Balance: $%.2f\n", account->balance);
}

// Define a function to close an account
void close_account(bank_account* account) {
    free(account);
}

// Define a main function
int main(int argc, char* argv[]) {
    srand(time(NULL));
    bank_account* my_account = open_account("My Account", 1000.00);
    deposit(my_account, 500.00);
    display_account(my_account);
    withdraw(my_account, 200.00);
    display_account(my_account);
    close_account(my_account);
    return 0;
}