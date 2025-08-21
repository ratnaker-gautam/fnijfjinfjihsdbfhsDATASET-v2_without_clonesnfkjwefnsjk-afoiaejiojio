//Code Llama-13B DATASET v1.0 Category: Banking Record System ; Style: high level of detail
#include <stdio.h>
    #include <stdlib.h>
    #include <string.h>

    // Define struct to represent a bank account
    struct BankAccount {
        int account_number;
        char name[50];
        float balance;
    };

    // Function to create a new bank account
    struct BankAccount create_account(int account_number, char* name, float balance) {
        struct BankAccount account;
        account.account_number = account_number;
        strcpy(account.name, name);
        account.balance = balance;
        return account;
    }

    // Function to deposit money into a bank account
    void deposit_money(struct BankAccount* account, float amount) {
        account->balance += amount;
    }

    // Function to withdraw money from a bank account
    void withdraw_money(struct BankAccount* account, float amount) {
        account->balance -= amount;
    }

    // Function to print a bank account's information
    void print_account_info(struct BankAccount account) {
        printf("Account number: %d\n", account.account_number);
        printf("Name: %s\n", account.name);
        printf("Balance: %f\n", account.balance);
    }

    int main() {
        // Create a new bank account
        struct BankAccount account = create_account(12345, "John Doe", 1000.00);

        // Deposit $500 into the account
        deposit_money(&account, 500.00);

        // Withdraw $200 from the account
        withdraw_money(&account, 200.00);

        // Print the account's information
        print_account_info(account);

        return 0;
    }