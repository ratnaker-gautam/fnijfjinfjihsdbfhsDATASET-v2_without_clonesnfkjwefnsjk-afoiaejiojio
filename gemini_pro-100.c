//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

struct account {
    char name[50];
    int account_number;
    double balance;
};

int main() {
    // Create an array of accounts
    struct account accounts[100];

    // Initialize the accounts
    for (int i = 0; i < 100; i++) {
        accounts[i].name[0] = '\0';
        accounts[i].account_number = 0;
        accounts[i].balance = 0.0;
    }

    // Get the user's input
    char input[100];
    printf("Welcome to the Happy Bank! How can I help you today?\n");
    printf("Enter a command (create, deposit, withdraw, balance, or quit): ");
    scanf("%s", input);

    // Process the user's input
    while (strcmp(input, "quit") != 0) {
        if (strcmp(input, "create") == 0) {
            // Create a new account
            char name[50];
            int account_number;
            double balance;

            printf("Enter your name: ");
            scanf("%s", name);

            printf("Enter your account number: ");
            scanf("%d", &account_number);

            printf("Enter your initial balance: ");
            scanf("%lf", &balance);

            // Find an empty slot in the accounts array
            int index = -1;
            for (int i = 0; i < 100; i++) {
                if (accounts[i].name[0] == '\0') {
                    index = i;
                    break;
                }
            }

            // If there is an empty slot, create the new account
            if (index != -1) {
                strcpy(accounts[index].name, name);
                accounts[index].account_number = account_number;
                accounts[index].balance = balance;

                printf("Account created successfully!\n");
            } else {
                printf("Sorry, we are out of accounts. Please try again later.\n");
            }
        } else if (strcmp(input, "deposit") == 0) {
            // Deposit money into an account
            int account_number;
            double amount;

            printf("Enter your account number: ");
            scanf("%d", &account_number);

            printf("Enter the amount you want to deposit: ");
            scanf("%lf", &amount);

            // Find the account with the given account number
            int index = -1;
            for (int i = 0; i < 100; i++) {
                if (accounts[i].account_number == account_number) {
                    index = i;
                    break;
                }
            }

            // If the account is found, deposit the money
            if (index != -1) {
                accounts[index].balance += amount;

                printf("Deposit successful! Your new balance is: $%.2lf\n", accounts[index].balance);
            } else {
                printf("Sorry, we could not find your account. Please try again.\n");
            }
        } else if (strcmp(input, "withdraw") == 0) {
            // Withdraw money from an account
            int account_number;
            double amount;

            printf("Enter your account number: ");
            scanf("%d", &account_number);

            printf("Enter the amount you want to withdraw: ");
            scanf("%lf", &amount);

            // Find the account with the given account number
            int index = -1;
            for (int i = 0; i < 100; i++) {
                if (accounts[i].account_number == account_number) {
                    index = i;
                    break;
                }
            }

            // If the account is found, withdraw the money
            if (index != -1) {
                if (accounts[index].balance >= amount) {
                    accounts[index].balance -= amount;

                    printf("Withdrawal successful! Your new balance is: $%.2lf\n", accounts[index].balance);
                } else {
                    printf("Sorry, you do not have enough money in your account to withdraw that amount.\n");
                }
            } else {
                printf("Sorry, we could not find your account. Please try again.\n");
            }
        } else if (strcmp(input, "balance") == 0) {
            // Display the balance of an account
            int account_number;

            printf("Enter your account number: ");
            scanf("%d", &account_number);

            // Find the account with the given account number
            int index = -1;
            for (int i = 0; i < 100; i++) {
                if (accounts[i].account_number == account_number) {
                    index = i;
                    break;
                }
            }

            // If the account is found, display the balance
            if (index != -1) {
                printf("Your balance is: $%.2lf\n", accounts[index].balance);
            } else {
                printf("Sorry, we could not find your account. Please try again.\n");
            }
        } else {
            printf("Invalid command. Please try again.\n");
        }

        printf("\nEnter a command (create, deposit, withdraw, balance, or quit): ");
        scanf("%s", input);
    }

    printf("Thank you for banking with the Happy Bank! Have a great day!\n");

    return 0;
}