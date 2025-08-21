//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: inquisitive
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

typedef struct {
    char name[50];
    int account_number;
    double balance;
} bank_account;

int main() {
    // Create an array of bank accounts
    bank_account accounts[100];

    // Initialize the accounts with some sample data
    for (int i = 0; i < 100; i++) {
        sprintf(accounts[i].name, "Customer %d", i);
        accounts[i].account_number = 1000000 + i;
        accounts[i].balance = 1000.00;
    }

    // Get the user's input
    int choice;
    int account_number;
    double amount;
    char name[50];

    do {
        // Display the menu of options
        printf("\nPlease choose an option:\n");
        printf("1. Create a new account\n");
        printf("2. Deposit money into an account\n");
        printf("3. Withdraw money from an account\n");
        printf("4. Get the balance of an account\n");
        printf("5. Quit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        // Perform the selected action
        switch (choice) {
            case 1:
                // Create a new account
                printf("Enter the name of the new customer: ");
                scanf("%s", name);
                printf("Enter the account number for the new customer: ");
                scanf("%d", &account_number);
                printf("Enter the initial balance for the new customer: ");
                scanf("%lf", &amount);

                // Check if the account number already exists
                for (int i = 0; i < 100; i++) {
                    if (accounts[i].account_number == account_number) {
                        printf("Error: Account number already exists.\n");
                        break;
                    }
                }

                // Create the new account
                strcpy(accounts[100].name, name);
                accounts[100].account_number = account_number;
                accounts[100].balance = amount;

                printf("New account created successfully.\n");
                break;

            case 2:
                // Deposit money into an account
                printf("Enter the account number of the account you want to deposit into: ");
                scanf("%d", &account_number);
                printf("Enter the amount you want to deposit: ");
                scanf("%lf", &amount);

                // Find the account
                int account_index = -1;
                for (int i = 0; i < 100; i++) {
                    if (accounts[i].account_number == account_number) {
                        account_index = i;
                        break;
                    }
                }

                // Check if the account exists
                if (account_index == -1) {
                    printf("Error: Account number not found.\n");
                } else {
                    // Deposit the money
                    accounts[account_index].balance += amount;

                    printf("Deposit successful. New balance: %.2f\n", accounts[account_index].balance);
                }
                break;

            case 3:
                // Withdraw money from an account
                printf("Enter the account number of the account you want to withdraw from: ");
                scanf("%d", &account_number);
                printf("Enter the amount you want to withdraw: ");
                scanf("%lf", &amount);

                // Find the account
                account_index = -1;
                for (int i = 0; i < 100; i++) {
                    if (accounts[i].account_number == account_number) {
                        account_index = i;
                        break;
                    }
                }

                // Check if the account exists
                if (account_index == -1) {
                    printf("Error: Account number not found.\n");
                } else {
                    // Withdraw the money
                    if (amount > accounts[account_index].balance) {
                        printf("Error: Insufficient funds.\n");
                    } else {
                        accounts[account_index].balance -= amount;

                        printf("Withdraw successful. New balance: %.2f\n", accounts[account_index].balance);
                    }
                }
                break;

            case 4:
                // Get the balance of an account
                printf("Enter the account number of the account you want to get the balance of: ");
                scanf("%d", &account_number);

                // Find the account
                account_index = -1;
                for (int i = 0; i < 100; i++) {
                    if (accounts[i].account_number == account_number) {
                        account_index = i;
                        break;
                    }
                }

                // Check if the account exists
                if (account_index == -1) {
                    printf("Error: Account number not found.\n");
                } else {
                    // Get the balance
                    printf("Balance: %.2f\n", accounts[account_index].balance);
                }
                break;

            case 5:
                // Quit the program
                printf("Thank you for using the banking record system. Goodbye!\n");
                break;

            default:
                // Invalid choice
                printf("Error: Invalid choice. Please enter a number between 1 and 5.\n");
        }
    } while (choice != 5);

    return 0;
}