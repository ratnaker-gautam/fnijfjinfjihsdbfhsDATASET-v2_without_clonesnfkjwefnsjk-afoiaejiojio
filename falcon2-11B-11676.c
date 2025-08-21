//Falcon2-11B DATASET v1.0 Category: Personal Finance Planner ; Style: visionary
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

struct account {
    char name[50];
    float balance;
};

struct account accounts[10];
int num_accounts = 0;

int main() {
    char name[50];
    float balance;
    int choice;

    // Create an array of accounts
    for (int i = 0; i < 10; i++) {
        accounts[i].name[0] = '\0';
        accounts[i].balance = 0.0;
        strcpy(accounts[i].name, "Account ");
        sprintf(accounts[i].name + 7, "%d", i + 1);
    }

    // Display menu
    printf("\nWelcome to the Personal Finance Planner!\n");
    printf("1. Create Account\n");
    printf("2. Deposit Money\n");
    printf("3. Withdraw Money\n");
    printf("4. Transfer Money\n");
    printf("5. View Account Balance\n");
    printf("6. Quit\n");
    printf("\nEnter your choice: ");
    scanf("%d", &choice);

    // Process user input
    while (choice!= 6) {
        switch (choice) {
            case 1:
                // Create account
                printf("\nCreate Account:\n");
                printf("Enter account name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                printf("Account %s created!\n", name);
                break;
            case 2:
                // Deposit money
                printf("\nDeposit Money:\n");
                printf("Enter account name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                printf("Enter deposit amount: ");
                scanf("%f", &balance);
                printf("Deposited $%.2f into account %s\n", balance, name);
                break;
            case 3:
                // Withdraw money
                printf("\nWithdraw Money:\n");
                printf("Enter account name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                printf("Enter withdrawal amount: ");
                scanf("%f", &balance);
                if (balance > 0) {
                    printf("Withdrew $%.2f from account %s\n", balance, name);
                    accounts[num_accounts - 1].balance -= balance;
                } else {
                    printf("Insufficient funds\n");
                }
                break;
            case 4:
                // Transfer money
                printf("\nTransfer Money:\n");
                printf("Enter source account name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                printf("Enter destination account name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                printf("Enter transfer amount: ");
                scanf("%f", &balance);
                if (balance > 0) {
                    accounts[num_accounts - 1].balance -= balance;
                    accounts[num_accounts - 2].balance += balance;
                    printf("Transferred $%.2f from account %s to account %s\n", balance, name, name);
                } else {
                    printf("Insufficient funds\n");
                }
                break;
            case 5:
                // View account balance
                printf("\nView Account Balance:\n");
                printf("Enter account name: ");
                fgets(name, sizeof(name), stdin);
                name[strcspn(name, "\n")] = '\0';
                printf("Account balance: $%.2f\n", accounts[num_accounts - 1].balance);
                break;
            default:
                printf("Invalid choice\n");
        }

        printf("\nEnter your choice: ");
        scanf("%d", &choice);
    }

    return 0;
}