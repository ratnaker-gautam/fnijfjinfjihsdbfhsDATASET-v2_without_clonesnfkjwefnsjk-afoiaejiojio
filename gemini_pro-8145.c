//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: random
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int account_number;
    double balance;
} account;

int main() {
    // Create an array of accounts
    account accounts[100];

    // Initialize the accounts
    for (int i = 0; i < 100; i++) {
        strcpy(accounts[i].name, "");
        accounts[i].account_number = 0;
        accounts[i].balance = 0.0;
    }

    // Get the user's input
    char input[100];
    while (strcmp(input, "quit") != 0) {
        printf("Enter a command (create, deposit, withdraw, balance, or quit): ");
        scanf("%s", input);

        // Create a new account
        if (strcmp(input, "create") == 0) {
            char name[50];
            int account_number;
            double balance;

            printf("Enter the account holder's name: ");
            scanf("%s", name);

            printf("Enter the account number: ");
            scanf("%d", &account_number);

            printf("Enter the initial balance: ");
            scanf("%lf", &balance);

            // Find an empty account slot
            int index = -1;
            for (int i = 0; i < 100; i++) {
                if (strcmp(accounts[i].name, "") == 0) {
                    index = i;
                    break;
                }
            }

            // Create the new account
            if (index != -1) {
                strcpy(accounts[index].name, name);
                accounts[index].account_number = account_number;
                accounts[index].balance = balance;

                printf("Account created successfully!\n");
            } else {
                printf("Error: No more accounts can be created.\n");
            }
        }

        // Deposit money into an account
        else if (strcmp(input, "deposit") == 0) {
            int account_number;
            double amount;

            printf("Enter the account number: ");
            scanf("%d", &account_number);

            printf("Enter the amount to deposit: ");
            scanf("%lf", &amount);

            // Find the account
            int index = -1;
            for (int i = 0; i < 100; i++) {
                if (accounts[i].account_number == account_number) {
                    index = i;
                    break;
                }
            }

            // Deposit the money
            if (index != -1) {
                accounts[index].balance += amount;

                printf("Deposit successful!\n");
            } else {
                printf("Error: Account not found.\n");
            }
        }

        // Withdraw money from an account
        else if (strcmp(input, "withdraw") == 0) {
            int account_number;
            double amount;

            printf("Enter the account number: ");
            scanf("%d", &account_number);

            printf("Enter the amount to withdraw: ");
            scanf("%lf", &amount);

            // Find the account
            int index = -1;
            for (int i = 0; i < 100; i++) {
                if (accounts[i].account_number == account_number) {
                    index = i;
                    break;
                }
            }

            // Withdraw the money
            if (index != -1) {
                if (accounts[index].balance >= amount) {
                    accounts[index].balance -= amount;

                    printf("Withdrawal successful!\n");
                } else {
                    printf("Error: Insufficient funds.\n");
                }
            } else {
                printf("Error: Account not found.\n");
            }
        }

        // Get the balance of an account
        else if (strcmp(input, "balance") == 0) {
            int account_number;

            printf("Enter the account number: ");
            scanf("%d", &account_number);

            // Find the account
            int index = -1;
            for (int i = 0; i < 100; i++) {
                if (accounts[i].account_number == account_number) {
                    index = i;
                    break;
                }
            }

            // Get the balance
            if (index != -1) {
                printf("Account balance: %.2f\n", accounts[index].balance);
            } else {
                printf("Error: Account not found.\n");
            }
        }
    }

    return 0;
}