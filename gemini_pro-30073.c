//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: Claude Shannon
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char *name;
    int account_number;
    double balance;
} account;

int main() {
    // Create an array of accounts.
    account accounts[100];

    // Initialize the accounts.
    for (int i = 0; i < 100; i++) {
        accounts[i].name = NULL;
        accounts[i].account_number = 0;
        accounts[i].balance = 0.0;
    }

    // Get the number of accounts from the user.
    int num_accounts;
    printf("Enter the number of accounts: ");
    scanf("%d", &num_accounts);

    // Get the information for each account.
    for (int i = 0; i < num_accounts; i++) {
        // Get the account name.
        char name[100];
        printf("Enter the account name: ");
        scanf("%s", name);

        // Allocate memory for the account name.
        accounts[i].name = malloc(strlen(name) + 1);

        // Copy the account name into the allocated memory.
        strcpy(accounts[i].name, name);

        // Get the account number.
        int account_number;
        printf("Enter the account number: ");
        scanf("%d", &account_number);

        // Store the account number.
        accounts[i].account_number = account_number;

        // Get the account balance.
        double balance;
        printf("Enter the account balance: ");
        scanf("%lf", &balance);

        // Store the account balance.
        accounts[i].balance = balance;
    }

    // Print the account information.
    for (int i = 0; i < num_accounts; i++) {
        printf("Account %d\n", i + 1);
        printf("Name: %s\n", accounts[i].name);
        printf("Account number: %d\n", accounts[i].account_number);
        printf("Balance: %lf\n", accounts[i].balance);
    }

    // Free the memory allocated for the account names.
    for (int i = 0; i < num_accounts; i++) {
        free(accounts[i].name);
    }

    return 0;
}