//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: surrealist
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_ACCOUNTS 10

typedef struct {
    char *name;
    double balance;
} account;

int main() {
    // Initialize random number generator
    srand(time(NULL));

    // Create an array of accounts
    account accounts[MAX_ACCOUNTS];

    // Initialize the accounts with random names and balances
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        accounts[i].name = malloc(10);
        sprintf(accounts[i].name, "Account %d", i);
        accounts[i].balance = rand() % 10000;
    }

    // Print the accounts
    printf("Your accounts:\n");
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
    }

    // Get the user's input
    char input[100];
    printf("Enter a command (deposit, withdraw, transfer, or quit): ");
    scanf("%s", input);

    // Execute the user's command
    while (strcmp(input, "quit") != 0) {
        if (strcmp(input, "deposit") == 0) {
            // Get the account name and amount to deposit
            char accountName[10];
            double amount;
            printf("Enter the account name: ");
            scanf("%s", accountName);
            printf("Enter the amount to deposit: ");
            scanf("%lf", &amount);

            // Find the account by name
            account *account = NULL;
            for (int i = 0; i < MAX_ACCOUNTS; i++) {
                if (strcmp(accounts[i].name, accountName) == 0) {
                    account = &accounts[i];
                    break;
                }
            }

            // If the account was found, deposit the amount
            if (account != NULL) {
                account->balance += amount;
                printf("Deposited $%.2f into %s.\n", amount, accountName);
            } else {
                printf("Invalid account name.\n");
            }
        } else if (strcmp(input, "withdraw") == 0) {
            // Get the account name and amount to withdraw
            char accountName[10];
            double amount;
            printf("Enter the account name: ");
            scanf("%s", accountName);
            printf("Enter the amount to withdraw: ");
            scanf("%lf", &amount);

            // Find the account by name
            account *account = NULL;
            for (int i = 0; i < MAX_ACCOUNTS; i++) {
                if (strcmp(accounts[i].name, accountName) == 0) {
                    account = &accounts[i];
                    break;
                }
            }

            // If the account was found, withdraw the amount
            if (account != NULL) {
                if (account->balance >= amount) {
                    account->balance -= amount;
                    printf("Withdrew $%.2f from %s.\n", amount, accountName);
                } else {
                    printf("Insufficient funds.\n");
                }
            } else {
                printf("Invalid account name.\n");
            }
        } else if (strcmp(input, "transfer") == 0) {
            // Get the source account name, destination account name, and amount to transfer
            char sourceAccountName[10];
            char destinationAccountName[10];
            double amount;
            printf("Enter the source account name: ");
            scanf("%s", sourceAccountName);
            printf("Enter the destination account name: ");
            scanf("%s", destinationAccountName);
            printf("Enter the amount to transfer: ");
            scanf("%lf", &amount);

            // Find the source account by name
            account *sourceAccount = NULL;
            for (int i = 0; i < MAX_ACCOUNTS; i++) {
                if (strcmp(accounts[i].name, sourceAccountName) == 0) {
                    sourceAccount = &accounts[i];
                    break;
                }
            }

            // Find the destination account by name
            account *destinationAccount = NULL;
            for (int i = 0; i < MAX_ACCOUNTS; i++) {
                if (strcmp(accounts[i].name, destinationAccountName) == 0) {
                    destinationAccount = &accounts[i];
                    break;
                }
            }

            // If the source and destination accounts were found, transfer the amount
            if (sourceAccount != NULL && destinationAccount != NULL) {
                if (sourceAccount->balance >= amount) {
                    sourceAccount->balance -= amount;
                    destinationAccount->balance += amount;
                    printf("Transferred $%.2f from %s to %s.\n", amount, sourceAccountName, destinationAccountName);
                } else {
                    printf("Insufficient funds.\n");
                }
            } else {
                printf("Invalid account name.\n");
            }
        } else if (strcmp(input, "quit") == 0) {
            // Exit the program
            break;
        } else {
            // Invalid command
            printf("Invalid command.\n");
        }

        // Get the user's input
        printf("Enter a command (deposit, withdraw, transfer, or quit): ");
        scanf("%s", input);
    }

    // Free the memory allocated for the accounts
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        free(accounts[i].name);
    }

    return 0;
}