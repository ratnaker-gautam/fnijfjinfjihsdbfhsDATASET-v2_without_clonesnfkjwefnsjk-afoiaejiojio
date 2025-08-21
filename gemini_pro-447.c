//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: happy
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int acc_num;
    char name[20];
    double balance;
} account;

int main() {
    // Create an array of accounts
    account accounts[100];

    // Initialize the accounts
    for (int i = 0; i < 100; i++) {
        accounts[i].acc_num = i;
        sprintf(accounts[i].name, "Customer %d", i);
        accounts[i].balance = 0.0;
    }

    // Display the accounts
    printf("Welcome to the Happy Bank!\n");
    printf("Here is a list of our valued customers:\n");
    for (int i = 0; i < 100; i++) {
        printf("%d\t%s\t%.2f\n", accounts[i].acc_num, accounts[i].name, accounts[i].balance);
    }

    // Get the user's input
    int choice;
    do {
        printf("\nWhat would you like to do?\n");
        printf("1. Deposit money\n");
        printf("2. Withdraw money\n");
        printf("3. Check balance\n");
        printf("4. Quit\n");
        scanf("%d", &choice);

        // Process the user's choice
        switch (choice) {
            case 1:
                // Deposit money
                int acc_num;
                double amount;
                printf("Enter the account number: ");
                scanf("%d", &acc_num);
                printf("Enter the amount to deposit: ");
                scanf("%lf", &amount);
                accounts[acc_num - 1].balance += amount;
                printf("Your new balance is %.2f\n", accounts[acc_num - 1].balance);
                break;
            case 2:
                // Withdraw money
                printf("Enter the account number: ");
                scanf("%d", &acc_num);
                printf("Enter the amount to withdraw: ");
                scanf("%lf", &amount);
                if (amount <= accounts[acc_num - 1].balance) {
                    accounts[acc_num - 1].balance -= amount;
                    printf("Your new balance is %.2f\n", accounts[acc_num - 1].balance);
                } else {
                    printf("Insufficient funds\n");
                }
                break;
            case 3:
                // Check balance
                printf("Enter the account number: ");
                scanf("%d", &acc_num);
                printf("Your balance is %.2f\n", accounts[acc_num - 1].balance);
                break;
            case 4:
                // Quit
                printf("Thank you for banking with us!\n");
                break;
            default:
                // Invalid input
                printf("Invalid choice\n");
        }
    } while (choice != 4);

    return 0;
}