//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: grateful
#include <stdio.h>
#include <stdlib.h>

struct account {
    char name[50];
    int account_number;
    double balance;
};

int main() {
    // Create an array of 10 accounts
    struct account accounts[10];

    // Initialize the accounts
    for (int i = 0; i < 10; i++) {
        sprintf(accounts[i].name, "Account %d", i + 1);
        accounts[i].account_number = 10000 + i;
        accounts[i].balance = 0.0;
    }

    // Get the user's choice
    int choice;
    do {
        printf("Please choose an option:\n");
        printf("1. Display account information\n");
        printf("2. Deposit money\n");
        printf("3. Withdraw money\n");
        printf("4. Quit\n");
        scanf("%d", &choice);

        // Process the user's choice
        switch (choice) {
            case 1:
                // Display account information
                for (int i = 0; i < 10; i++) {
                    printf("Account %d:\n", accounts[i].account_number);
                    printf("Name: %s\n", accounts[i].name);
                    printf("Balance: %.2f\n", accounts[i].balance);
                    printf("\n");
                }
                break;
            case 2:
                // Deposit money
                int account_number;
                double amount;
                printf("Enter the account number: ");
                scanf("%d", &account_number);
                printf("Enter the amount to deposit: ");
                scanf("%lf", &amount);

                // Find the account
                struct account *account = NULL;
                for (int i = 0; i < 10; i++) {
                    if (accounts[i].account_number == account_number) {
                        account = &accounts[i];
                        break;
                    }
                }

                // Deposit the money
                if (account != NULL) {
                    account->balance += amount;
                    printf("The new balance is: %.2f\n", account->balance);
                } else {
                    printf("Invalid account number\n");
                }
                break;
            case 3:
                // Withdraw money
                printf("Enter the account number: ");
                scanf("%d", &account_number);
                printf("Enter the amount to withdraw: ");
                scanf("%lf", &amount);

                // Find the account
                account = NULL;
                for (int i = 0; i < 10; i++) {
                    if (accounts[i].account_number == account_number) {
                        account = &accounts[i];
                        break;
                    }
                }

                // Withdraw the money
                if (account != NULL) {
                    if (account->balance >= amount) {
                        account->balance -= amount;
                        printf("The new balance is: %.2f\n", account->balance);
                    } else {
                        printf("Insufficient funds\n");
                    }
                } else {
                    printf("Invalid account number\n");
                }
                break;
            case 4:
                // Quit
                printf("Thank you for using our banking system\n");
                break;
            default:
                printf("Invalid choice\n");
        }
    } while (choice != 4);

    return 0;
}