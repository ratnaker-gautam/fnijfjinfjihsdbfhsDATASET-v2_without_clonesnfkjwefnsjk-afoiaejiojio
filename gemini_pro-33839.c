//GEMINI-pro DATASET v1.0 Category: Personal Finance Planner ; Style: sophisticated
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNTS 10
#define MAX_TRANSACTIONS 100

typedef struct {
    char name[100];
    double balance;
} account_t;

typedef struct {
    char date[11];
    char description[100];
    double amount;
} transaction_t;

int main() {
    // Initialize the accounts array
    account_t accounts[MAX_ACCOUNTS];
    for (int i = 0; i < MAX_ACCOUNTS; i++) {
        strcpy(accounts[i].name, "");
        accounts[i].balance = 0.0;
    }

    // Initialize the transactions array
    transaction_t transactions[MAX_TRANSACTIONS];
    for (int i = 0; i < MAX_TRANSACTIONS; i++) {
        strcpy(transactions[i].date, "");
        strcpy(transactions[i].description, "");
        transactions[i].amount = 0.0;
    }

    // Get the user's input
    char input[100];
    while (1) {
        printf("Enter a command (add, remove, list, quit): ");
        scanf("%s", input);

        // Add a new account
        if (strcmp(input, "add") == 0) {
            char name[100];
            double balance;

            printf("Enter the account name: ");
            scanf("%s", name);

            printf("Enter the account balance: ");
            scanf("%lf", &balance);

            // Find an empty slot in the accounts array
            int i;
            for (i = 0; i < MAX_ACCOUNTS; i++) {
                if (strlen(accounts[i].name) == 0) {
                    break;
                }
            }

            // If there are no empty slots, print an error message
            if (i == MAX_ACCOUNTS) {
                printf("Error: Maximum number of accounts reached.\n");
            } else {
                // Add the new account to the array
                strcpy(accounts[i].name, name);
                accounts[i].balance = balance;

                printf("Account added successfully.\n");
            }
        }

        // Remove an account
        else if (strcmp(input, "remove") == 0) {
            char name[100];

            printf("Enter the account name: ");
            scanf("%s", name);

            // Find the account in the array
            int i;
            for (i = 0; i < MAX_ACCOUNTS; i++) {
                if (strcmp(accounts[i].name, name) == 0) {
                    break;
                }
            }

            // If the account was not found, print an error message
            if (i == MAX_ACCOUNTS) {
                printf("Error: Account not found.\n");
            } else {
                // Remove the account from the array
                strcpy(accounts[i].name, "");
                accounts[i].balance = 0.0;

                printf("Account removed successfully.\n");
            }
        }

        // List the accounts
        else if (strcmp(input, "list") == 0) {
            for (int i = 0; i < MAX_ACCOUNTS; i++) {
                if (strlen(accounts[i].name) > 0) {
                    printf("%s: $%.2f\n", accounts[i].name, accounts[i].balance);
                }
            }
        }

        // Quit the program
        else if (strcmp(input, "quit") == 0) {
            break;
        }

        // Invalid input
        else {
            printf("Error: Invalid command.\n");
        }
    }

    return 0;
}