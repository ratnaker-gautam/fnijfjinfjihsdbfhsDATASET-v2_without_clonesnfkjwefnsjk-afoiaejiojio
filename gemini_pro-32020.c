//GEMINI-pro DATASET v1.0 Category: Banking Record System ; Style: enthusiastic
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

// Record structure to store account details
typedef struct {
    char name[50];
    char account_number[20];
    double balance;
} Account;

// Function to create a new account
Account create_account() {
    Account account;
    printf("Enter your name: ");
    scanf(" %[^\n]%*c", account.name);
    printf("Enter your account number: ");
    scanf("%s", account.account_number);
    printf("Enter your initial balance: ");
    scanf("%lf", &account.balance);
    return account;
}

// Function to deposit money into an account
void deposit_money(Account *account) {
    double amount;
    printf("Enter the amount you want to deposit: ");
    scanf("%lf", &amount);
    account->balance += amount;
    printf("Your new balance is %.2lf\n", account->balance);
}

// Function to withdraw money from an account
void withdraw_money(Account *account) {
    double amount;
    printf("Enter the amount you want to withdraw: ");
    scanf("%lf", &amount);
    if (amount <= account->balance) {
        account->balance -= amount;
        printf("Your new balance is %.2lf\n", account->balance);
    } else {
        printf("Insufficient funds\n");
    }
}

// Function to display account details
void display_account_details(Account account) {
    printf("\nAccount Details\n");
    printf("Name: %s\n", account.name);
    printf("Account Number: %s\n", account.account_number);
    printf("Balance: %.2lf\n", account.balance);
}

// Main function
int main() {
    // Create an array of accounts
    Account accounts[100];
    int num_accounts = 0;

    // Loop to perform banking operations
    while (1) {
        int choice;
        printf("\nWelcome to the banking system!\n");
        printf("1. Create a new account\n");
        printf("2. Deposit money\n");
        printf("3. Withdraw money\n");
        printf("4. Display account details\n");
        printf("5. Exit\n");
        printf("Enter your choice: ");
        scanf("%d", &choice);

        switch (choice) {
            case 1:
                // Create a new account
                accounts[num_accounts] = create_account();
                num_accounts++;
                printf("Account created successfully!\n");
                break;
            case 2:
                // Deposit money
                char account_number[20];
                printf("Enter your account number: ");
                scanf("%s", account_number);
                int account_index = -1;
                for (int i = 0; i < num_accounts; i++) {
                    if (strcmp(accounts[i].account_number, account_number) == 0) {
                        account_index = i;
                        break;
                    }
                }
                if (account_index != -1) {
                    deposit_money(&accounts[account_index]);
                } else {
                    printf("Account not found\n");
                }
                break;
            case 3:
                // Withdraw money
                printf("Enter your account number: ");
                scanf("%s", account_number);
                account_index = -1;
                for (int i = 0; i < num_accounts; i++) {
                    if (strcmp(accounts[i].account_number, account_number) == 0) {
                        account_index = i;
                        break;
                    }
                }
                if (account_index != -1) {
                    withdraw_money(&accounts[account_index]);
                } else {
                    printf("Account not found\n");
                }
                break;
            case 4:
                // Display account details
                printf("Enter your account number: ");
                scanf("%s", account_number);
                account_index = -1;
                for (int i = 0; i < num_accounts; i++) {
                    if (strcmp(accounts[i].account_number, account_number) == 0) {
                        account_index = i;
                        break;
                    }
                }
                if (account_index != -1) {
                    display_account_details(accounts[account_index]);
                } else {
                    printf("Account not found\n");
                }
                break;
            case 5:
                // Exit the program
                printf("Thank you for using the banking system!\n");
                return 0;
            default:
                printf("Invalid choice\n");
        }
    }

    return 0;
}