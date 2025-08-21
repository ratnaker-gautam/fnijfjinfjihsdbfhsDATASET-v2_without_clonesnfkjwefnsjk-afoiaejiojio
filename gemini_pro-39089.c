//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: energetic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    char account_number[20];
    double balance;
} account;

int main() {
    // Create a bank of 10 accounts
    account bank[10];

    // Initialize the accounts
    for (int i = 0; i < 10; i++) {
        strcpy(bank[i].name, "");
        strcpy(bank[i].account_number, "");
        bank[i].balance = 0.0;
    }

    // Get the user's input
    char input[50];
    int account_number;
    double amount;

    while (1) {
        printf("Enter a command: ");
        gets(input);

        // Parse the input
        char *command = strtok(input, " ");
        char *args = strtok(NULL, " ");

        // Execute the command
        if (strcmp(command, "create") == 0) {
            // Create a new account
            strcpy(bank[account_number].name, args);
            strcpy(bank[account_number].account_number, args);
            bank[account_number].balance = 0.0;
            printf("Account created successfully.\n");
        } else if (strcmp(command, "deposit") == 0) {
            // Deposit money into an account
            account_number = atoi(args);
            amount = atof(strtok(NULL, " "));
            bank[account_number].balance += amount;
            printf("Deposit successful.\n");
        } else if (strcmp(command, "withdraw") == 0) {
            // Withdraw money from an account
            account_number = atoi(args);
            amount = atof(strtok(NULL, " "));
            if (bank[account_number].balance >= amount) {
                bank[account_number].balance -= amount;
                printf("Withdrawal successful.\n");
            } else {
                printf("Insufficient funds.\n");
            }
        } else if (strcmp(command, "balance") == 0) {
            // Get the balance of an account
            account_number = atoi(args);
            printf("Balance: %.2f\n", bank[account_number].balance);
        } else if (strcmp(command, "quit") == 0) {
            // Quit the program
            break;
        } else {
            // Invalid command
            printf("Invalid command.\n");
        }
    }

    return 0;
}