//Falcon2-11B DATASET v1.0 Category: Banking Record System ; Style: accurate
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_ACCOUNT_NAME_LENGTH 20
#define MAX_ACCOUNT_NUMBER_LENGTH 20
#define MAX_BALANCE_LENGTH 10

struct account {
    char name[MAX_ACCOUNT_NAME_LENGTH];
    char account_number[MAX_ACCOUNT_NUMBER_LENGTH];
    int balance;
};

int main() {
    struct account accounts[100];
    int num_accounts = 0;

    // Initialize the accounts array
    for (int i = 0; i < 100; i++) {
        accounts[i].name[0] = '\0';
        accounts[i].account_number[0] = '\0';
        accounts[i].balance = 0;
    }

    // Create some accounts
    char* account_names[] = {"John Doe", "Jane Smith", "Alice Johnson"};
    char* account_numbers[] = {"123456789", "987654321", "654321098"};

    for (int i = 0; i < 3; i++) {
        strcpy(accounts[i].name, account_names[i]);
        strcpy(accounts[i].account_number, account_numbers[i]);
        accounts[i].balance = 1000;
        num_accounts++;
    }

    // Print the accounts
    printf("Accounts:\n");
    for (int i = 0; i < num_accounts; i++) {
        printf("Name: %s\n", accounts[i].name);
        printf("Account Number: %s\n", accounts[i].account_number);
        printf("Balance: %d\n", accounts[i].balance);
    }

    // Deposit money into an account
    printf("Enter account number: ");
    int account_number;
    scanf("%d", &account_number);
    if (account_number >= 0 && account_number < num_accounts) {
        int amount;
        printf("Enter deposit amount: ");
        scanf("%d", &amount);
        accounts[account_number].balance += amount;
        printf("Deposit successful: %d\n", amount);
    } else {
        printf("Invalid account number\n");
    }

    // Withdraw money from an account
    printf("Enter account number: ");
    account_number = 0;
    scanf("%d", &account_number);
    if (account_number >= 0 && account_number < num_accounts) {
        int amount;
        printf("Enter withdrawal amount: ");
        scanf("%d", &amount);
        if (amount <= accounts[account_number].balance) {
            accounts[account_number].balance -= amount;
            printf("Withdrawal successful: %d\n", amount);
        } else {
            printf("Insufficient funds\n");
        }
    } else {
        printf("Invalid account number\n");
    }

    return 0;
}