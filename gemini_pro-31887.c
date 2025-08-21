//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    int account_number;
    char name[50];
    double balance;
} account;

int main() {
    // Create an array of accounts
    account accounts[100];

    // Populate the array with some sample data
    for (int i = 0; i < 100; i++) {
        accounts[i].account_number = i + 1;
        sprintf(accounts[i].name, "Customer %d", i + 1);
        accounts[i].balance = rand() % 10000;
    }

    // Get the user's input
    char input[100];
    printf("Enter a command (deposit, withdraw, balance, or quit): ");
    gets(input);

    // Process the user's input
    while (strcmp(input, "quit") != 0) {
        if (strcmp(input, "deposit") == 0) {
            // Get the account number
            int account_number;
            printf("Enter the account number: ");
            scanf("%d", &account_number);

            // Get the amount to deposit
            double amount;
            printf("Enter the amount to deposit: ");
            scanf("%lf", &amount);

            // Deposit the amount
            accounts[account_number - 1].balance += amount;

            // Print the new balance
            printf("The new balance is: %.2lf\n", accounts[account_number - 1].balance);
        } else if (strcmp(input, "withdraw") == 0) {
            // Get the account number
            int account_number;
            printf("Enter the account number: ");
            scanf("%d", &account_number);

            // Get the amount to withdraw
            double amount;
            printf("Enter the amount to withdraw: ");
            scanf("%lf", &amount);

            // Withdraw the amount
            accounts[account_number - 1].balance -= amount;

            // Print the new balance
            printf("The new balance is: %.2lf\n", accounts[account_number - 1].balance);
        } else if (strcmp(input, "balance") == 0) {
            // Get the account number
            int account_number;
            printf("Enter the account number: ");
            scanf("%d", &account_number);

            // Print the balance
            printf("The balance is: %.2lf\n", accounts[account_number - 1].balance);
        }

        // Get the user's input
        printf("Enter a command (deposit, withdraw, balance, or quit): ");
        gets(input);
    }

    return 0;
}