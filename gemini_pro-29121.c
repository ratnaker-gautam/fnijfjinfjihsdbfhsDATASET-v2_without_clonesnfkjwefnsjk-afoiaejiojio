//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: standalone
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char account_number[20];
    double balance;
} account;

int main() {
    // Create an array of accounts
    account accounts[100];

    // Initialize the accounts
    for (int i = 0; i < 100; i++) {
        strcpy(accounts[i].name, "");
        strcpy(accounts[i].account_number, "");
        accounts[i].balance = 0.0;
    }

    // Get the user's input
    char input[100];
    while (1) {
        printf("> ");
        fgets(input, 100, stdin);

        // Parse the input
        char *command = strtok(input, " ");
        if (strcmp(command, "create") == 0) {
            // Create a new account
            char *name = strtok(NULL, " ");
            char *account_number = strtok(NULL, " ");
            double balance = atof(strtok(NULL, " "));

            strcpy(accounts[0].name, name);
            strcpy(accounts[0].account_number, account_number);
            accounts[0].balance = balance;

            printf("Account created.\n");
        } else if (strcmp(command, "deposit") == 0) {
            // Deposit money into an account
            char *account_number = strtok(NULL, " ");
            double amount = atof(strtok(NULL, " "));

            for (int i = 0; i < 100; i++) {
                if (strcmp(accounts[i].account_number, account_number) == 0) {
                    accounts[i].balance += amount;

                    printf("Deposit successful.\n");

                    break;
                }
            }
        } else if (strcmp(command, "withdraw") == 0) {
            // Withdraw money from an account
            char *account_number = strtok(NULL, " ");
            double amount = atof(strtok(NULL, " "));

            for (int i = 0; i < 100; i++) {
                if (strcmp(accounts[i].account_number, account_number) == 0) {
                    if (accounts[i].balance >= amount) {
                        accounts[i].balance -= amount;

                        printf("Withdrawal successful.\n");
                    } else {
                        printf("Insufficient funds.\n");
                    }

                    break;
                }
            }
        } else if (strcmp(command, "balance") == 0) {
            // Get the balance of an account
            char *account_number = strtok(NULL, " ");

            for (int i = 0; i < 100; i++) {
                if (strcmp(accounts[i].account_number, account_number) == 0) {
                    printf("Balance: %.2f\n", accounts[i].balance);

                    break;
                }
            }
        } else if (strcmp(command, "exit") == 0) {
            // Exit the program
            break;
        } else {
            // Invalid command
            printf("Invalid command.\n");
        }
    }

    return 0;
}